#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "telemetry.h"


int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        printf("Mission Control 1.0.0\n");
        return 0;
    }

    if (argc == 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
        printf("Mission Control\n");
        printf("Usage: %s <oxygen-percent> <reactor-temp-c>\n", argv[0]);
        printf("Options:\n");
        printf("  --version    Show application version\n");
        printf("  -h, --help       Show help information\n");
        return 0;
    }


    if (argc != 3 || strcmp(argv[1], "--version") == 0 ||
		     strcmp(argv[1], "--help") == 0 ||
                     strcmp(argv[1], "-h") == 0) {
        fprintf(stderr, "Usage: %s <oxygen-percent> <reactor-temp-c>\n", argv[0]);
        fprintf(stderr, "       %s --version\n", argv[0]);
        fprintf(stderr, "       %s -h or --help\n", argv[0]);
        return 2;
    }

    const int oxygen = atoi(argv[1]);
    const int temperature = atoi(argv[2]);
    const enum mission_status status = mission_status_for(oxygen, temperature);

    printf("oxygen=%d%% reactor=%dC mission=%s\n", oxygen, temperature,
           mission_status_name(status));
    return status == MISSION_GO ? 0 : 1;
}
