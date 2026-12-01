#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    int quota_limit;
} Policy;

bool feature_flag = true;
bool red_button = false;

void old_quota_check(void) {
    printf("[OLD] Legacy quota check completed.\n");
}

void new_quota_check(Policy *policy) {
    printf("[NEW] Checking new quota policy...\n");
    fflush(stdout);

    printf("Quota limit: %d\n", policy->quota_limit);
}

void service_control(Policy *policy) {

    if (red_button) {
        printf("[RED BUTTON] New feature disabled.\n");
        old_quota_check();
        return;
    }

    if (feature_flag) {
        printf("[FEATURE FLAG] ON\n");
        new_quota_check(policy);
    } else {
        printf("[FEATURE FLAG] OFF\n");
        old_quota_check();
    }
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s on|off|emergency\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "on") == 0) {
        feature_flag = true;
    } else if (strcmp(argv[1], "off") == 0) {
        feature_flag = false;
    } else if (strcmp(argv[1], "emergency") == 0) {
        red_button = true;
    } else {
        printf("Invalid mode.\n");
        return 1;
    }

    printf("Service Control started.\n");

    Policy *policy = NULL;

    printf("Policy received from database.\n");

    service_control(policy);

    printf("Service Control completed successfully.\n");

    return 0;
}
