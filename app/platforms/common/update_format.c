#include "updater.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define JSMN_STATIC
#define JSMN_STRICT
#include "jsmn.h"

static bool normalize_sd(const char *launched, char out[512]) {
    if (!launched || !*launched) return false;
    size_t n = strlen(launched);
    if (n >= 500) return false;
    char path[512];
    if (launched[0] == '"' && n >= 2 && launched[n - 1] == '"') {
        memcpy(path, launched + 1, n - 2); path[n - 2] = 0;
    } else strcpy(path, launched);
    for (char *p = path; *p; ++p) if (*p == '\\') *p = '/';
    const char *relative = path;
    if (!strncasecmp(relative, "sdmc:", 5)) relative += 5;
    else if (*relative != '/' && strncasecmp(relative, "switch/", 7)) return false;
    while (*relative == '/') ++relative;
    if (!*relative || strchr(relative, ':') || strstr(relative, "..")) return false;
    size_t len = strlen(relative);
    if (len < 5 || strcasecmp(relative + len - 4, ".nro")) return false;
    return snprintf(out, 512, "sdmc:/%s", relative) < 512;
}
bool sl_update_resolve_target(const char *launched, char out[512], sl_update_probe_fn probe,
                              void *context) {
    if (!probe || !out) return false;
    out[0] = 0;
    char candidate[512];
    if (normalize_sd(launched, candidate) && probe(candidate, context)) {
        strcpy(out, candidate); return true;
    }
    /* Narrow fallback: do not scan the SD card and do not touch an unrelated NRO.
     * Ambiguous copies are rejected rather than updating an arbitrary file. */
    static const char *const known[] = {
        "sdmc:/switch/switchplay/SwitchPlay.nro", "sdmc:/switch/SwitchPlay.nro",
        "sdmc:/SwitchPlay.nro"
    };
    for (unsigned i = 0; i < sizeof(known)/sizeof(known[0]); ++i)
        if (probe(known[i], context)) {
            if (out[0]) { out[0] = 0; return false; }
            strcpy(out, known[i]);
        }
    return out[0] != 0;
}
static bool equal(const char *s, const jsmntok_t *t, const char *value) {
    return (size_t)(t->end - t->start) == strlen(value) &&
           !memcmp(s + t->start, value, strlen(value));
}
/* Index of the value token after `index`'s whole subtree. */
static int skip(const jsmntok_t *t, int count, int index) {
    int end = t[index].end;
    ++index;
    while (index < count && t[index].start < end)
        ++index;
    return index;
}
static int member(const char *s, const jsmntok_t *t, int count, int object, const char *key) {
    if (object < 0 || t[object].type != JSMN_OBJECT)
        return -1;
    for (int i = object + 1; i + 1 < count && t[i].start < t[object].end;) {
        if (t[i].type != JSMN_STRING)
            return -1;
        if (equal(s, &t[i], key))
            return i + 1;
        i = skip(t, count, i + 1);
    }
    return -1;
}
/* Printable ASCII only: names and URLs we accept have no escapes. */
static bool ascii(const char *s, const jsmntok_t *t, char *out, size_t cap) {
    size_t n = (size_t)(t->end - t->start);
    if (t->type != JSMN_STRING || !n || n >= cap)
        return false;
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = s[t->start + i];
        if (c < 33 || c > 126 || c == '\\')
            return false;
        out[i] = (char)c;
    }
    out[n] = 0;
    return true;
}
static bool parse_version(const char *v, unsigned part[3]) {
    for (int i = 0; i < 3; ++i) {
        if (*v < '0' || *v > '9')
            return false;
        char *end;
        unsigned long n = strtoul(v, &end, 10);
        if (n > 99999 || (i < 2 && *end != '.') || (i == 2 && *end))
            return false;
        part[i] = (unsigned)n;
        v = end + (i < 2);
    }
    return true;
}
bool sl_update_newer(const char *candidate, const char *current) {
    unsigned a[3], b[3];
    if (!candidate || !current || !parse_version(candidate, a) || !parse_version(current, b))
        return false;
    for (int i = 0; i < 3; ++i)
        if (a[i] != b[i])
            return a[i] > b[i];
    return false;
}
/* Only the two fixed assets in the selected SwitchPlay release are valid. */
static bool release_url(const char *url, const char *tag, const char *name) {
    char expected[512];
    int n = snprintf(expected, sizeof(expected), "%s%s/%s", SL_UPDATE_DOWNLOADS, tag, name);
    return n > 0 && (size_t)n < sizeof(expected) && !strcmp(url, expected);
}
bool sl_update_parse_release(const unsigned char *json, size_t size, sl_update_release *out) {
    memset(out, 0, sizeof(*out));
    if (!json || !size || size > 262144)
        return false;
    const char *s = (const char *)json;
    jsmn_parser p;
    jsmn_init(&p);
    int count = jsmn_parse(&p, s, size, NULL, 0);
    if (count <= 0 || count > 16384)
        return false;
    jsmntok_t *t = malloc(sizeof(*t) * (size_t)count);
    if (!t)
        return false;
    jsmn_init(&p);
    bool ok = jsmn_parse(&p, s, size, t, (unsigned)count) == count;
    char tag[24];
    int tag_index = ok ? member(s, t, count, 0, "tag_name") : -1;
    int draft = ok ? member(s, t, count, 0, "draft") : -1;
    int prerelease = ok ? member(s, t, count, 0, "prerelease") : -1;
    int assets = ok ? member(s, t, count, 0, "assets") : -1;
    ok = tag_index >= 0 && assets >= 0 && t[assets].type == JSMN_ARRAY &&
         ascii(s, &t[tag_index], tag, sizeof(tag)) && tag[0] == 'v' &&
         strlen(tag + 1) < sizeof(out->version) && (draft >= 0 && equal(s, &t[draft], "false")) &&
         (prerelease >= 0 && equal(s, &t[prerelease], "false"));
    if (ok) {
        unsigned parts[3];
        strcpy(out->version, tag + 1);
        ok = parse_version(out->version, parts);
    }
    for (int i = assets + 1, n = 0; ok && n < t[assets].size && i < count; ++n) {
        int name = member(s, t, count, i, "name"),
            url = member(s, t, count, i, "browser_download_url"),
            bytes = member(s, t, count, i, "size");
        char asset_name[128], asset_url[512];
        if (name >= 0 && url >= 0 && ascii(s, &t[name], asset_name, sizeof(asset_name)) &&
            ascii(s, &t[url], asset_url, sizeof(asset_url))) {
            if (!strcmp(asset_name, "SHA256SUMS.txt")) {
                if (out->sums_url[0] || !release_url(asset_url, tag, asset_name)) ok = false;
                else strcpy(out->sums_url, asset_url);
            } else if (!strcmp(asset_name, "SwitchPlay.nro")) {
                if (out->nro_url[0] || !release_url(asset_url, tag, asset_name) ||
                    bytes < 0 || t[bytes].type != JSMN_PRIMITIVE) ok = false;
                else {
                    uint64_t n = 0;
                    for (int j = t[bytes].start; j < t[bytes].end; ++j) {
                        unsigned digit = (unsigned)(s[j] - '0');
                        if (digit > 9 || n > (UINT64_MAX - digit) / 10) { ok = false; break; }
                        n = n * 10 + digit;
                    }
                    if (ok) {
                        strcpy(out->nro_name, asset_name);
                        strcpy(out->nro_url, asset_url);
                        out->nro_size = n;
                    }
                }
            }
        }
        i = skip(t, count, i);
    }
    free(t);
    /* Both are required: never install an NRO without its published checksum. */
    ok = ok && out->nro_url[0] && out->sums_url[0] && out->nro_size > 0;
    if (!ok)
        memset(out, 0, sizeof(*out));
    return ok;
}
static int hex(int c) {
    return c >= '0' && c <= '9'   ? c - '0'
           : c >= 'a' && c <= 'f' ? c - 'a' + 10
           : c >= 'A' && c <= 'F' ? c - 'A' + 10
                                  : -1;
}
/* sha256sum format: 64 hex digits, two spaces (or space and *), file name. */
bool sl_update_find_digest(const unsigned char *sums, size_t size, const char *name,
                           uint8_t digest[32]) {
    const char *s = (const char *)sums, *end = s + size;
    size_t name_len = strlen(name);
    while (s < end) {
        const char *eol = memchr(s, '\n', (size_t)(end - s));
        if (!eol)
            eol = end;
        size_t len = (size_t)(eol - s);
        if (len && s[len - 1] == '\r')
            --len;
        if (len == 66 + name_len && (s[65] == ' ' || s[65] == '*') && s[64] == ' ' &&
            !memcmp(s + 66, name, name_len)) {
            for (int i = 0; i < 32; ++i) {
                int hi = hex(s[2 * i]), lo = hex(s[2 * i + 1]);
                if (hi < 0 || lo < 0)
                    return false;
                digest[i] = (uint8_t)(hi << 4 | lo);
            }
            return true;
        }
        s = eol + 1;
    }
    return false;
}
