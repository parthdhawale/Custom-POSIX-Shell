#include<unistd.h>
#include<vector>
#include<iostream>
#include<cstring>
#include<fcntl.h>
#include<sys/wait.h>

using namespace std;

void pipeline(char* input_line){
    vector<char*> commands;
    char* token = strtok(input_line, "|");
    while(token != NULL){
        commands.push_back(token);
        token = strtok(NULL, "|");
    }

    int total_cmds = commands.size();
    int pipefds[2*(total_cmds) - 1];

    for(int i = 0; i < total_cmds -1 ; i++){
        if(pipe(pipefds + i*2) < 0){
            perror("pipe");
            return;
        }
    }

    for(int i = 0; i < total_cmds; i++){
        pid_t pid = fork();
        if(pid == 0){
            if(i > 0){
                dup2(pipefds[(i-1)*2], STDIN_FILENO);
            }
            if(i < total_cmds - 1){
                dup2(pipefds[i*2+1], STDOUT_FILENO);
            }
            for(int k = 0; k < 2*(total_cmds-1); k++){
                close(pipefds[k]);
            }

            vector<char*> args;
            char* arg = strtok(commands[i], " \t\n");
            string inputFile, outputFile;
            bool append = false;

            while(arg != NULL){
                if(strcmp(arg, "<") == 0){
                    arg = strtok(NULL, " \t\n");
                    if(arg){
                        inputFile = arg;
                    }
                }
                else if(strcmp(arg, ">") == 0){
                    arg = strtok(NULL, " \t\n");
                    if(arg){
                        outputFile = arg;
                        append = false;
                    }
                }
                else if(strcmp(arg, ">>") == 0){
                    arg = strtok(NULL, " \t\n");
                    if(arg){
                        outputFile = arg;
                        append = true;
                    }
                }
                else{
                    args.push_back(arg);
                }
                arg = strtok(NULL, " \t\n");
            }
            args.push_back(NULL);

            if(!inputFile.empty()){
                int fd = open(inputFile.c_str(), O_RDONLY);
                if(fd < 0){
                    perror("open input");
                    exit(1);
                }
                dup2(fd, STDIN_FILENO);
                close(fd);
            }

            if(!outputFile.empty()){
                int fd;
                if(append){
                    fd = open(outputFile.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
                }
                else fd = open(outputFile.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if(fd < 0){
                    perror("open output");
                    exit(1);
                }
                dup2(fd, STDOUT_FILENO);
                close(fd);
            }

            execvp(args[0], args.data());
            perror("execvp failed");
            exit(EXIT_FAILURE);
        }
        else if(pid < 0){
            perror("fork");
            return;
        }
    }

    for(int i = 0; i < 2*(total_cmds - 1); i++){
        close(pipefds[i]);
    }

    for(int i = 0; i < total_cmds; i++){
        wait(NULL);
    }


}