#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int quota_limit;
} Policy;

int check_quota(Policy *policy) {

    printf("Checking quota policy...\n");

    if (policy == NULL) {
        printf("[ERROR] Invalid policy data.\n");
        printf("[PROTECTION] NULL pointer detected.\n");

        return 0;
    }

    printf("Quota limit: %d\n", policy->quota_limit);

    return 1;
}

int main(void) {

    printf("Service Control started.\n");

    Policy valid_policy = {1000};
    Policy *policy = &valid_policy;

    printf("Policy received from database.\n");

    if (check_quota(policy)) {
        printf("Request accepted.\n");
    } else {
        printf("Request rejected safely.\n");
    }

    printf("Service Control is still running.\n");

    return 0;
}
