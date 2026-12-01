#include <stdio.h>
#include <stdlib.h>

#define CLIENTS 100
#define DB_CAPACITY 10
#define MAX_TIME 300
#define MAX_BACKOFF 32

typedef struct {
    int id;
    int completed;
    int next_retry;
    int retry_count;
    int backoff;
} Client;

typedef enum {
    IMMEDIATE,
    EXPONENTIAL,
    JITTER
} Strategy;

const char *strategy_name(Strategy strategy) {
    switch (strategy) {
        case IMMEDIATE:
            return "Immediate Retry";

        case EXPONENTIAL:
            return "Exponential Backoff";

        case JITTER:
            return "Exponential Backoff + Jitter";
    }

    return "Unknown";
}

int get_delay(Client *client, Strategy strategy) {

    int delay = 1;

    if (strategy == EXPONENTIAL) {

        delay = client->backoff;

    } else if (strategy == JITTER) {

        delay = 1 + rand() % client->backoff;
    }

    if (client->backoff < MAX_BACKOFF) {
        client->backoff *= 2;

        if (client->backoff > MAX_BACKOFF) {
            client->backoff = MAX_BACKOFF;
        }
    }

    return delay;
}

void simulate(Strategy strategy, FILE *csv) {

    Client clients[CLIENTS];

    int completed = 0;
    int total_requests = 0;
    int total_failed = 0;
    int overload_seconds = 0;
    int peak_requests = 0;
    int recovery_time = -1;

    for (int i = 0; i < CLIENTS; i++) {

        clients[i].id = i + 1;
        clients[i].completed = 0;
        clients[i].next_retry = 0;
        clients[i].retry_count = 0;
        clients[i].backoff = 1;
    }

    printf("\n====================================\n");
    printf("Strategy: %s\n", strategy_name(strategy));
    printf("====================================\n");

    printf("%-8s %-10s %-10s %-10s %-10s\n",
           "Time",
           "Requests",
           "Success",
           "Failed",
           "Recovered");

    for (int t = 0; t < MAX_TIME; t++) {

        int requests = 0;
        int success = 0;
        int failed = 0;

        for (int i = 0; i < CLIENTS; i++) {

            Client *client = &clients[i];

            if (client->completed)
                continue;

            if (client->next_retry > t)
                continue;

            requests++;
            total_requests++;

            if (success < DB_CAPACITY) {

                client->completed = 1;

                success++;
                completed++;

            } else {

                failed++;
                total_failed++;

                client->retry_count++;

                int delay = get_delay(client, strategy);

                client->next_retry = t + delay;
            }
        }

        if (requests > DB_CAPACITY)
            overload_seconds++;

        if (requests > peak_requests)
            peak_requests = requests;

        printf("%-8d %-10d %-10d %-10d %-10d\n",
               t,
               requests,
               success,
               failed,
               completed);

        fprintf(csv, "%s,%d,%d,%d,%d,%d\n",
                strategy_name(strategy),
                t,
                requests,
                success,
                failed,
                completed);

        if (completed == CLIENTS) {

            recovery_time = t + 1;
            break;
        }
    }

    printf("\n========== SUMMARY ==========\n");

    printf("Strategy: %s\n",
           strategy_name(strategy));

    printf("Total clients: %d\n", CLIENTS);

    printf("Recovered clients: %d\n", completed);

    printf("Total requests: %d\n", total_requests);

    printf("Failed requests: %d\n", total_failed);

    printf("Peak requests/sec: %d\n", peak_requests);

    printf("Overload seconds: %d\n", overload_seconds);

    if (recovery_time >= 0) {
        printf("Recovery time: %d seconds\n",
               recovery_time);
    } else {
        printf("Recovery incomplete\n");
    }

    printf("=============================\n");
}

int main(void) {

    srand(42);

    FILE *csv = fopen("results.csv", "w");

    if (csv == NULL) {
        perror("results.csv");
        return 1;
    }

    fprintf(csv,
        "Strategy,Time,Requests,Success,Failed,Recovered\n");

    simulate(IMMEDIATE, csv);

    simulate(EXPONENTIAL, csv);

    simulate(JITTER, csv);

    fclose(csv);

    printf("\nResults saved to results.csv\n");

    return 0;
}
