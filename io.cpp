#include "commands.h"
#include<iostream>
#include<vector>
#include<string>
#include<unistd.h>
#include<sys/wait.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<cstring>
#include<cstdlib>

void io_command(char* args[]){
    if(args[0] == NULL){
        return;
    }

    vector<char*> clean_args;
    string input;
    string output;
    bool append = false;
    bool background = false;

    for(int i = 0; args[i] != NULL; i++){
        if(strcmp(args[i], "<") == 0){
            if(args[i+1] != NULL){
                input = args[i+1];
                i++;
            } else {
                cerr << "syntax error" << endl;
                return;
            }
        }
        else if(strcmp(args[i], ">") == 0){
            if(args[i+1] != NULL){
                output = args[i+1];
                append = false;
                i++;
            } else {
                cerr << "syntax error" << endl;
                return;
            }
        }
        else if(strcmp(args[i], ">>") == 0){
            if(args[i+1] != NULL){
                output = args[i+1];
                append = true;
                i++;
            } else {
                cerr << "syntax error" << endl;
                return;
            }
        }
        else if(strcmp(args[i], "&") == 0){
            background = true;
        }
        else{
            clean_args.push_back(args[i]);
        }
    }
    clean_args.push_back(NULL);

    

    pid_t pid = fork();
    if(pid == -1){
        perror("fork");
        return;
    }

    if(pid == 0){
        if(!input.empty()){
            int inputfd = open(input.c_str(), O_RDONLY);
            if(inputfd == -1){
                perror("Error while opening input file");
                exit(EXIT_FAILURE);
            }
            dup2(inputfd, STDIN_FILENO);
            close(inputfd);
        }

        if(!output.empty()){
            int outputfd;
            if(append){
                outputfd = open(output.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
            } else {
                outputfd = open(output.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
            }
            if(outputfd == -1){
                perror("Error while opening output file");
                exit(EXIT_FAILURE);
            }
            dup2(outputfd, STDOUT_FILENO);
            close(outputfd);
        }

        execvp(clean_args[0], clean_args.data());
        perror(clean_args[0]); // if exec fails
        exit(EXIT_FAILURE);
    }
    else {
        if(!background){
            int status;
            waitpid(pid, &status, 0);
        } else {
            cout << "[" << pid << "]" << endl;
        }
    }
}
