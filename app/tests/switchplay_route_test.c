#include "network_stats_file.h"
#include <assert.h>
int main(void) {
    for (unsigned requested = 0; requested <= 3; ++requested)
        for (unsigned video = 0; video <= 1; ++video)
            for (unsigned readable = 0; readable <= 1; ++readable) {
                unsigned baseline = requested == 0 && video && !readable ? 3 : requested;
                assert(sl_network_stats_connect_action_route(requested, video, readable, false) == baseline);
                assert(sl_network_stats_connect_action_route(requested, video, readable, true) == requested);
            }
}
