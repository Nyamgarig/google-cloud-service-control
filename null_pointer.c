#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int quota_limit;
} Policy;

void check_quota(Policy *policy) {
    printf("Checking quota policy...\n");
    fflush(stdout);

    printf("Quota limit: %d\n", policy->quota_limit);
}

int main(void) {
    printf("Service Control started.\n");

    Policy *policy = NULL;

    printf("Policy received from database.\n");

    check_quota(policy);

    printf("Request accepted.\n");

    return 0;
}

