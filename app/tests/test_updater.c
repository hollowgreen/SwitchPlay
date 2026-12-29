#include "updater.h"
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* Horizon's rename() refuses to replace an existing file. */
static bool no_replace;
int __real_rename(const char *from, const char *to);
int __wrap_rename(const char *from, const char *to) {
    if (no_replace && access(to, F_OK) == 0) {
        errno = EEXIST;
        return -1;
    }
    return __real_rename(from, to);
}

#define DL          SL_UPDATE_DOWNLOADS "v0.2.2/"
static const unsigned char PAYLOAD[128] = {[16]='N', [17]='R', [18]='O', [19]='0', [24]=128, [127]=42};
#define PAYLOAD_SHA "7ccc4eb4b176af46a783b6883e510e6becd80fcc1841e7e6d1979be87a21def3"
static const char release_json[] =
    "{\"url\":\"https://api.github.com/repos/hollowgreen/SwitchPlay/releases/1\",\"tag_name\":\"v0.2.2\","
    "\"name\":\"NSteamLink v0.2.2\",\"draft\":false,\"prerelease\":false,"
    "\"body\":\"# NSteamLink v0.2.2\\n\\n\\u4e2d\\u6587 \\\"quoted\\\" {not: json}\","
    "\"assets\":[{\"name\":\"build_identity.json\",\"size\":137,\"browser_download_url\":\"" DL
    "build_identity.json\"},{\"name\":\"SwitchPlay.nro\",\"size\":128,"
    "\"uploader\":{\"login\":\"x\",\"size\":5},\"browser_download_url\":\"" DL
    "SwitchPlay.nro\"},{\"name\":\"SHA256SUMS.txt\",\"size\":270,"
    "\"browser_download_url\":\"" DL "SHA256SUMS.txt\"}]}";
static const char sums[] =
    "f0125ddd3108c2ee585fcaa49900e7839c0f289ac6c7d49c97f32db6d1c2af65  "
    "build_identity.json\r\n" PAYLOAD_SHA "  SwitchPlay.nro\r\n";

static void parse(void) {
    sl_update_release r;
    assert(sl_update_parse_release((const void *)release_json, strlen(release_json), &r));
    assert(!strcmp(r.version, "0.2.2") && r.nro_size == 128);
    assert(!strcmp(r.nro_name, "SwitchPlay.nro"));
    assert(!strcmp(r.nro_url, DL "SwitchPlay.nro"));
    assert(!strcmp(r.sums_url, DL "SHA256SUMS.txt"));

    /* Each of these must be rejected. */
    const char *bad[][2] = {
        {"\"prerelease\":false", "\"prerelease\":true"},
        {"\"draft\":false", "\"draft\":true"},
        {"\"tag_name\":\"v0.2.2\"", "\"tag_name\":\"0.2.2\""},
        {"\"tag_name\":\"v0.2.2\"", "\"tag_name\":\"v0.2.2-rc1\""},
        {"\"name\":\"SHA256SUMS.txt\"", "\"name\":\"SHA256SUMS-wrong.txt\""},
        /* An asset hosted outside this repository's release downloads. */
        {DL "SwitchPlay.nro", "https://example.com/SwitchPlay.nro"},
        /* An unexpected executable filename is rejected. */
        {"\"name\":\"SwitchPlay.nro\"", "\"name\":\"Other.nro\""},
    };
    for (size_t i = 0; i < sizeof(bad) / sizeof(bad[0]); ++i) {
        char json[2048];
        const char *at = strstr(release_json, bad[i][0]);
        assert(at);
        snprintf(json, sizeof(json), "%.*s%s%s", (int)(at - release_json), release_json, bad[i][1],
                 at + strlen(bad[i][0]));
        assert(!sl_update_parse_release((const void *)json, strlen(json), &r));
    }
    assert(!sl_update_parse_release((const void *)"{", 1, &r));
    assert(!sl_update_parse_release((const void *)"[]", 2, &r));
}

static void versions(void) {
    assert(sl_update_newer("0.2.2", "0.2.1"));
    assert(sl_update_newer("0.10.0", "0.9.9"));
    assert(sl_update_newer("1.0.0", "0.99.99"));
    assert(!sl_update_newer("0.2.1", "0.2.1"));
    assert(!sl_update_newer("0.2.0", "0.2.1"));
    assert(!sl_update_newer("0.2", "0.1.0"));
    assert(!sl_update_newer("0.2.2-rc1", "0.2.1"));
    assert(!sl_update_newer("0.2.2", "0.2.1+abc"));
    assert(!sl_update_newer("a.b.c", "0.0.1"));
}

static void digests(void) {
    uint8_t d[32];
    assert(
        sl_update_find_digest((const void *)sums, strlen(sums), "SwitchPlay.nro", d));
    assert(d[0] == 0x7c && d[31] == 0xf3);
    assert(!sl_update_find_digest((const void *)sums, strlen(sums), "SwitchPlay", d));
    assert(!sl_update_find_digest((const void *)sums, strlen(sums), "SHA256SUMS.txt", d));
    const char binary[] = PAYLOAD_SHA " *name.nro\n";
    assert(sl_update_find_digest((const void *)binary, strlen(binary), "name.nro", d));
    const char bad_hex[] = "zz" PAYLOAD_SHA "  name.nro\n";
    assert(!sl_update_find_digest((const void *)bad_hex, strlen(bad_hex), "name.nro", d));
}

/* Fake network: one release, its checksums and a download body. */
typedef struct fake {
    const char *json, *fallback_json;
    const void *payload;
    size_t payload_size;
    bool fail_download;
    int api_calls, fallback_calls;
} fake;
static bool fake_fetch(const char *url, size_t limit, unsigned char **data, size_t *size,
                       void *ctx) {
    fake *f = ctx;
    const char *body = !strcmp(url, SL_UPDATE_API)     ? (++f->api_calls, f->json)
                       : !strcmp(url, SL_UPDATE_FALLBACK_API) ? (++f->fallback_calls, f->fallback_json)
                       : !strcmp(url, DL "SHA256SUMS.txt") ? sums
                                                       : NULL;
    if (!body || strlen(body) > limit)
        return false;
    *size = strlen(body);
    *data = malloc(*size);
    memcpy(*data, body, *size);
    return true;
}
static bool fake_download(const char *url, uint64_t limit, int fd, void *ctx) {
    fake *f = ctx;
    assert(!strcmp(url, DL "SwitchPlay.nro") && limit == 128);
    if (f->fail_download)
        return false;
    return write(fd, f->payload, f->payload_size) == (ssize_t)f->payload_size;
}

static sl_update_status wait_for(sl_updater *u, sl_update_state state) {
    sl_update_status s = {0};
    for (int i = 0; i < 5000; ++i) {
        if (sl_updater_poll(u, &s) && s.state == state)
            return s;
        usleep(1000);
    }
    fprintf(stderr, "timed out waiting for update state %d (last %d)\n", state, s.state);
    abort();
}
static void write_text(const char *path, const char *text) {
    FILE *f = fopen(path, "wb");
    assert(f && fputs(text, f) >= 0 && fclose(f) == 0);
}
static bool has_text(const char *path, const char *text) {
    char buffer[64] = {0};
    FILE *f = fopen(path, "rb");
    if (!f)
        return false;
    size_t n = fread(buffer, 1, sizeof(buffer) - 1, f);
    fclose(f);
    return n == strlen(text) && !memcmp(buffer, text, n);
}
static bool has_payload(const char *path) {
    unsigned char b[sizeof(PAYLOAD) + 1];
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    size_t n = fread(b, 1, sizeof(b), f);
    fclose(f);
    return n == sizeof(PAYLOAD) && !memcmp(b, PAYLOAD, sizeof(PAYLOAD));
}
static bool exists(const char *path) {
    return access(path, F_OK) == 0;
}

static void install(bool horizon) {
    no_replace = horizon;
    char dir[] = "/tmp/nsl-updater-XXXXXX", launched[256], shortcut[256], leftover[300];
    assert(mkdtemp(dir));
    snprintf(launched, sizeof(launched), "%s/launched.nro", dir);
    snprintf(shortcut, sizeof(shortcut), "%s/nsteamlink.nro", dir);
    write_text(launched, "old");
    write_text(shortcut, "old");
    const char *targets[] = {launched, shortcut, launched};
    fake f = {.json = release_json, .payload = PAYLOAD, .payload_size = sizeof(PAYLOAD)};
    sl_updater *u = sl_updater_create("0.2.1", targets, 3, fake_fetch, fake_download, &f);
    assert(u);
    sl_update_status s = wait_for(u, SL_UPDATE_AVAILABLE);
    assert(!strcmp(s.version, "0.2.2"));
    assert(sl_updater_install(u));
    /* Polling reports the latest state; INSTALLING may already be over. */
    s = wait_for(u, SL_UPDATE_INSTALLED);
    assert(s.error == SL_UPDATE_OK);
    assert(has_payload(launched) && has_payload(shortcut));
    const char *suffixes[] = {".download", ".old"};
    for (int i = 0; i < 2; ++i) {
        snprintf(leftover, sizeof(leftover), "%s%s", launched, suffixes[i]);
        assert(!exists(leftover));
        snprintf(leftover, sizeof(leftover), "%s%s", shortcut, suffixes[i]);
        assert(!exists(leftover));
    }
    sl_updater_destroy(u);
    assert(f.api_calls == 1);
    unlink(launched);
    unlink(shortcut);
    rmdir(dir);
    no_replace = false;
}

/* A failed install leaves the installed NRO untouched and can be retried. */
static void failures(void) {
    no_replace = true;
    char dir[] = "/tmp/nsl-updater-XXXXXX", launched[256], leftover[300];
    assert(mkdtemp(dir));
    snprintf(launched, sizeof(launched), "%s/launched.nro", dir);
    write_text(launched, "old");
    const char *targets[] = {launched};

    fake f = {.json = release_json, .payload = "NRO payload v0.2.X\n", .payload_size = 19};
    sl_updater *u = sl_updater_create("0.2.1", targets, 1, fake_fetch, fake_download, &f);
    wait_for(u, SL_UPDATE_AVAILABLE);
    assert(sl_updater_install(u));
    sl_update_status s = wait_for(u, SL_UPDATE_FAILED);
    assert(s.error == SL_UPDATE_ERROR_VERIFY && has_text(launched, "old"));

    f.fail_download = true;
    assert(sl_updater_install(u));
    s = wait_for(u, SL_UPDATE_FAILED);
    assert(s.error == SL_UPDATE_ERROR_DOWNLOAD && has_text(launched, "old"));

    f.fail_download = false;
    f.payload = PAYLOAD;
    f.payload_size = sizeof(PAYLOAD);
    assert(sl_updater_install(u));
    wait_for(u, SL_UPDATE_INSTALLED);
    assert(has_payload(launched));
    snprintf(leftover, sizeof(leftover), "%s.download", launched);
    assert(!exists(leftover));
    sl_updater_destroy(u);
    unlink(launched);
    rmdir(dir);
    no_replace = false;
}

static void nothing_to_install(void) {
    /* Already current: nothing offered, install refused. */
    fake f = {.json = release_json, .payload = PAYLOAD, .payload_size = sizeof(PAYLOAD)};
    const char *targets[] = {"/nonexistent/launched.nro"};
    sl_updater *u = sl_updater_create("0.2.2", targets, 1, fake_fetch, fake_download, &f);
    wait_for(u, SL_UPDATE_CURRENT);
    assert(!sl_updater_install(u));
    sl_updater_destroy(u);

    /* No NRO to replace: no check at all. */
    assert(!sl_updater_create("0.2.1", NULL, 0, fake_fetch, fake_download, &f));
    assert(!sl_updater_create("0.2.1", targets, 0, fake_fetch, fake_download, &f));

    /* A check that fails offers nothing. */
    f.json = "not json";
    u = sl_updater_create("0.2.1", targets, 1, fake_fetch, fake_download, &f);
    wait_for(u, SL_UPDATE_CHECK_FAILED);
    sl_updater_destroy(u);
}

typedef struct known_paths { const char *a, *b; } known_paths;
static bool own_path(const char *path, void *ctx) {
    known_paths *p = ctx;
    return (p->a && !strcmp(path, p->a)) || (p->b && !strcmp(path, p->b));
}
static void paths(void) {
    const char *standard = "sdmc:/switch/switchplay/SwitchPlay.nro";
    known_paths known = {standard, NULL};
    char out[512];
    assert(sl_update_resolve_target(NULL, out, own_path, &known) && !strcmp(out, standard));
    assert(sl_update_resolve_target("/switch/switchplay/SwitchPlay.nro", out, own_path, &known) && !strcmp(out, standard));
    assert(sl_update_resolve_target("switch/switchplay/SwitchPlay.nro", out, own_path, &known) && !strcmp(out, standard));
    assert(sl_update_resolve_target("\"sdmc:/switch/switchplay/SwitchPlay.nro\"", out, own_path, &known) && !strcmp(out, standard));
    assert(sl_update_resolve_target("sdmc://switch/switchplay/SwitchPlay.nro", out, own_path, &known) && !strcmp(out, standard));
    known.b = "sdmc:/switch/SwitchPlay.nro";
    assert(!sl_update_resolve_target(NULL, out, own_path, &known));
    assert(sl_update_resolve_target(known.b, out, own_path, &known) && !strcmp(out, known.b));
    known = (known_paths){"sdmc:/switch/switchplay/SwitchPlay (1).nro", NULL};
    assert(sl_update_resolve_target(known.a, out, own_path, &known) && !strcmp(out, known.a));
    assert(!sl_update_resolve_target("sdmc:/switch/../test.nro", out, own_path, &known));
    assert(!sl_update_resolve_target("other:/switch/SwitchPlay.nro", out, own_path, &known));
    assert(!sl_update_resolve_target("sdmc:/switch/Other.nro", out, own_path, &known));
}
static void fallback(void) {
    fake f = {.json = NULL, .fallback_json = release_json, .payload = PAYLOAD,
              .payload_size = sizeof(PAYLOAD)};
    const char *targets[] = {"/nonexistent/launched.nro"};
    sl_updater *u = sl_updater_create("0.2.1", targets, 1, fake_fetch, fake_download, &f);
    assert(u);
    wait_for(u, SL_UPDATE_AVAILABLE);
    sl_updater_destroy(u);
    assert(f.api_calls == 1 && f.fallback_calls == 1);
}
int main(void) {
    paths();
    fallback();
    parse();
    versions();
    digests();
    install(false);
    install(true);
    failures();
    nothing_to_install();
    printf("updater tests OK\n");
    return 0;
}
