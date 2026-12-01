#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {

    int max_restarts = 5;

    printf("=== SERVICE CONTROL SUPERVISOR ===\n");

    for (int i = 0; i < max_restarts; i++) {

        printf("\n[SUPERVISOR] Starting attempt %d\n", i + 1);
        fflush(stdout);

        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            return 1;
        }

	if (pid == 0) {

    		if (i < 3) {

        		execl("./feature_flag",
              			"feature_flag", "on", (char *)NULL);

    		} else {

	        	printf("[EMERGENCY] Activating Red Button.\n");
	        	fflush(stdout);

	        	execl("./feature_flag",
	              		"feature_flag", "emergency", (char *)NULL);
	    	}

	    	perror("execl");
	    	_exit(127);
	}	

        int status;

        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid");
            return 1;
        }

        if (WIFSIGNALED(status)) {

            printf("[SUPERVISOR] Process crashed.\n");

            printf("[SUPERVISOR] Signal: %d\n",
                   WTERMSIG(status));

            printf("[SUPERVISOR] Restart required.\n");

        } else {

            printf("[SUPERVISOR] Process exited.\n");
            break;
        }

        sleep(1);
    }

    printf("\n[SUPERVISOR] Monitoring finished.\n");

    return 0;
}
