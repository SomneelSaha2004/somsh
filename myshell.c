/**
 * CS2106 AY25/26 Semester 1 - Lab 2
 *
 * This file contains function definitions. Your implementation should go in
 * this file.
 */
#include <sys/types.h>

#include "myshell.h"
#include <unistd.h>
#include <wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <signal.h>
struct PCBTable table[MAX_PROCESSES];
void my_init(void)
{

    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        struct PCBTable curr = {0, 0, -1};
        table[i] = curr;
    }
}

void my_info(size_t num_tokens, char **tokens)
{
    if (num_tokens != 3)
    {
        fprintf(stderr, "wrong command\n");
    }
    else
    {
        int option = atoi(tokens[1]);
        int sum = 0;
        switch (option)
        {
        case 0:
            for (int i = 0; i < MAX_PROCESSES; i++)
            {
                if (table[i].status == 1)
                {
                    printf("[%d] Exited %d\n", table[i].pid, table[i].exitCode);
                }
                else if (table[i].status == 2)
                {
                    printf("[%d] Running\n", table[i].pid);
                }else if(table[i].status==3){
                    printf("[%d] Terminating\n", table[i].pid);
                }
            }
            break;
        case 1:
            for (int i = 0; i < MAX_PROCESSES; i++)
            {
                if (table[i].status == 1)
                {
                    sum += 1;
                }
            }
            printf("Total exited process : %d\n", sum);
            break;
        case 2:
            for (int i = 0; i < MAX_PROCESSES; i++)
            {
                if (table[i].status == 2)
                {
                    sum += 1;
                }
            }
            printf("Total running process : %d\n", sum);
            break;
        case 3:
        for (int i = 0; i < MAX_PROCESSES; i++)
            {
                if (table[i].status == 3)
                {
                    sum += 1;
                }
            }
            printf("Total terminating process : %d\n", sum);
            break;
        default:
            printf("wrong command\n");
        }
    }
}

void my_wait(size_t num_tokens, char **tokens)
{
    if (num_tokens != 3)
    {
        printf("wrong command\n");
    }
    else
    {
        pid_t input_pid = atoi(tokens[1]);
        for (int i = 0; i < MAX_PROCESSES; i++)
        {
            if (table[i].pid == input_pid)
            {
                if (table[i].status == 2)
                {
                    int s;
                    waitpid(input_pid, &s, 0);
                    if (WIFEXITED(s))
                    {
                        table[i].exitCode = WEXITSTATUS(s);
                    }
                    table[i].status = 1;
                }
            }
        }
    }
}

void my_terminate(size_t num_tokens, char **tokens)
{
    if (num_tokens != 3)
    {
        printf("wrong command\n");
    }
    else
    {
        pid_t input_pid = atoi(tokens[1]);
        for (int i = 0; i < MAX_PROCESSES; i++)
        {
            if (table[i].pid == input_pid)
            {
                if (table[i].status == 2)
                {

                    kill(input_pid, SIGTERM);
                    table[i].status = 3;
                }
            }
        }
    }
}

void run_foreground_command(char **command_tokens) {
    int index = -1;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (table[i].pid == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        fprintf(stderr, "Process Table is Full!\n");
        return;
    }

    char* in = "";
    char* out = "";
    char* err = "";
    int i = 0;
    char* curr;
    while ((curr = command_tokens[i]) !=NULL){
        i++;
        if(strcmp(curr,"<")==0){
            in = command_tokens[i];
            command_tokens[i] = NULL;
            command_tokens[i-1] = NULL;
            i++;
        } else if(strcmp(curr,">")==0){
            out = command_tokens[i];
            command_tokens[i] =  NULL;
            command_tokens[i-1] = NULL;
            i++;
        }else if(strcmp(curr,"2>")==0){
            err = command_tokens[i];
            command_tokens[i] = NULL;
            command_tokens[i-1] = NULL;
            i++;
        }
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed!");
        return;
    }

    if (pid == 0) { // Child Process
        int input,output,error;
        if(strcmp(in,"")){
         input = open(in,O_RDONLY);
         if(input<0){
            fprintf(stderr,"%s does not exit\n",in);
            exit(1);
        }
         dup2(input, STDIN_FILENO);
         close(input);
        }
        if(strcmp(out,"")){
             output =  open(out, O_WRONLY|O_CREAT|O_TRUNC,0644);
             dup2(output, STDOUT_FILENO);
             close(output);
        }
        if(strcmp(err,"")){
            error =  open(err, O_WRONLY|O_CREAT|O_TRUNC,0644);
             dup2(error, STDERR_FILENO);
             close(error);
        }

        
        if (execvp(command_tokens[0], command_tokens) == -1) {
            fprintf(stderr, "%s not found\n", command_tokens[0]);
            exit(1);
        }
    } else { 
        table[index].pid = pid;
        table[index].status = 2; 
        table[index].exitCode = -1;

        int status;
        waitpid(pid, &status, 0); 

        
        if (WIFEXITED(status)) {
            table[index].exitCode = WEXITSTATUS(status);
        } else if (WIFSIGNALED(status)) {
            table[index].exitCode = WTERMSIG(status);
        }
        table[index].status = 1; // "Exited"
    }
}
void run_background_command(char **command_tokens){
    int index = -1;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (table[i].pid == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        fprintf(stderr, "Process Table is Full!\n");
        return;
    }
    char* in = "";
    char* out = "";
    char* err = "";
    int i = 0;
    char* curr;
    while ((curr = command_tokens[i]) !=NULL){
        i++;
        if(strcmp(curr,"<")==0){
            in = command_tokens[i];
            command_tokens[i] = NULL;
            command_tokens[i-1] = NULL;
            i++;
        } else if(strcmp(curr,">")==0){
            out = command_tokens[i];
            command_tokens[i] =  NULL;
            command_tokens[i-1] = NULL;
            i++;
        }else if(strcmp(curr,"2>")==0){
            err = command_tokens[i];
            command_tokens[i] = NULL;
            command_tokens[i-1] = NULL;
            i++;
        }
    }
    //fprintf(stderr, "[DEBUG] Parsing result: in='%s', out='%s', err='%s'\n", in, out, err);
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed!");
        return;
    }

    if (pid == 0) { // Child Process
        int input,output,error;
        if(strcmp(in,"")){
         input = open(in,O_RDONLY);
         if(input<0){
            fprintf(stderr,"%s does not exit\n",in);
            exit(1);
        }
         dup2(input, STDIN_FILENO);
         close(input);
        }
        if(strcmp(out,"")){
             output =  open(out, O_WRONLY|O_CREAT|O_TRUNC,0644);
             dup2(output, STDOUT_FILENO);
             close(output);
        }
        if(strcmp(err,"")){
            error =  open(err, O_WRONLY|O_CREAT|O_TRUNC,0644);
             dup2(error, STDERR_FILENO);
             close(error);
        }

        if (execvp(command_tokens[0], command_tokens) == -1) {
            fprintf(stderr, "%s not found\n", command_tokens[0]);
            exit(1);
        }
    } else { 
        table[index].pid = pid;
        table[index].status = 2; 
        table[index].exitCode = -1;
        printf("Child [%d] running in background\n",pid);
    }
}
void my_process_command(size_t num_tokens, char **tokens)
{

    int status;
    pid_t terminated_pid;
    // At the start of my_process_command
    while ((terminated_pid = waitpid(-1, &status, WNOHANG)) > 0)
    {
        for (int i = 0; i < MAX_PROCESSES; i++)
        {
            if (table[i].pid == terminated_pid)
            {

                if (WIFEXITED(status))
                {
                    // Process exited normally
                    table[i].exitCode = WEXITSTATUS(status);
                }
                else if (WIFSIGNALED(status))
                {
                    // Process was terminated by a signal
                    table[i].exitCode = WTERMSIG(status);
                }

                table[i].status = 1; // Mark as Exited
                break;
            }
        }
    }

    if (strcmp(tokens[0], "info") == 0)
    {
        my_info(num_tokens, tokens);
        // Return after handling info
    }
    else if (strcmp(tokens[0], "wait") == 0)
    {
        my_wait(num_tokens, tokens);
    }
    else if (strcmp(tokens[0], "terminate") == 0)
    {
        my_terminate(num_tokens, tokens);
    }
    else
    {
        int is_chained = 0;
        for (int i = 0; i < num_tokens - 1; i++) { // num_tokens-1 to ignore the final NULL
            if (strcmp(tokens[i], ";") == 0) {
                is_chained = 1;
                break;
            }
        }


        // If no semicolons were found, run as a single command
        if (!is_chained) {
            // Your old logic for single foreground/background commands
            int background = 0;
            if (num_tokens > 1 && strcmp(tokens[num_tokens - 2], "&") == 0) {
                background = 1;
                tokens[num_tokens - 2] = NULL;
            }

            if (background) {
                run_background_command(tokens);
            } else {
                run_foreground_command(tokens);
            }
        } else{
            int start_of_command = 0;
            for (int i = 0; i < num_tokens; i++) {
                if (tokens[i] == NULL || strcmp(tokens[i], ";") == 0) {
                    if (tokens[i] != NULL) {
                        tokens[i] = NULL;
                    }
                    run_foreground_command(&tokens[start_of_command]);
                    start_of_command = i + 1;
                }
            }
        }
    }
}

void my_quit(void)
{

    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        if (table[i].status == 2)
        {
            if (kill(table[i].pid, SIGTERM) == 0)
            {
                printf("Killing [%d]\n", table[i].pid);
            }
        }
    }

    printf("\nGoodbye!\n");
}
