#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#define MAX_ARGS 20

int cd(char *args[]);

int redirect(char *args[]);

int main(int argc, char *argv[]) {
    int interactive = 1;

    if (argc > 1){
        // name of script == first input
        if (freopen(argv[1], "r", stdin) == NULL){
            fprintf(stderr, "Can't read from file %s\n", argv[1]);
            fprintf(stderr, "Exiting.\n");
            exit(1);
        }
        
        interactive = 0;
    }

    do {
        // string for buffer
        char buf[1024];

        // prompt
        if (interactive == 1){
        printf(">> ");
        }
    
        //input from keyboard
        if(fgets(buf, sizeof(buf), stdin) == NULL){
            break;
        }
        buf[strcspn(buf, "\n")] = '\0';
        
        // remove comments from files
        buf[strcspn(buf, "#")] = '\0';

        // split
        char *args[MAX_ARGS];
        int nargs = 0;

        args[nargs] = strtok(buf, " ");
        while(args[nargs] != NULL && nargs < MAX_ARGS - 1){
            args[++nargs] = strtok(NULL, " ");
        }

        args[nargs] = NULL;
        
        // args[0] == NULL
        if (args[0] == NULL){
            continue;
        }

        if (strcmp(args[0], "exit") == 0){
            break;
        }

        //fork and exec
        pid_t pid = fork();
        
        if (pid < 0){
            perror("fork");
            continue;
        }

        if (pid > 0){
            //parent -> wait for child to finish
            wait(NULL);
        }else{
            // child -> run process
            if(redirect(args) == -1){
                fprintf(stderr, "Could not redirect\n");
                _exit(1);
            }

            if (args[0] == NULL){
                _exit(0);
            }

            // execution
            execvp(args[0], args);
        
            // something went wrong with exec
            perror(args[0]);
            _exit(1);
        }
    } while (1);
    
    return 0;
}

// handle redirect
// return 1 if success
// return 0 if no redirect
// return -1 if error

int redirect(char *args[]){
    for (int i = 0; args[i] != NULL; i++){
        if (strcmp(args[i], ">") == 0){
            // no next argument
            if (args[i+1] == NULL){
                return -1;
            }

            // assume next arg is the file to write to
            if (freopen(args[i+1], "w", stdout) == NULL){
                return -1;
            }

            // terminate args at ">"
            args[i] = NULL;
        }
        else if (strcmp(args[i], "<") == 0){
            
            if (args[i+1] == NULL){
                return -1;
            }
            
            if (freopen(args[i+1], "r", stdin) == NULL){
                return -1;
            }

            args[i] = NULL;
        }   
        else if (strcmp(args[i], ">>") == 0){
            
            if (args[i+1] == NULL){
                return -1;
            }

            if (freopen(args[i+1], "a", stdout) == NULL){
                return -1;
            }

            args[i] = NULL;
        }
        else if (strcmp(args[i], "2>") == 0){
            
            if (args[i+1] == NULL){
                return -1;
            }

            if (freopen(args[i+1], "w", stderr) == NULL){
                return -1;
            }

            args[i] = NULL;
        }
    }
    return 0;
}


