#include "commands.h"
#include<iostream>
#include<unistd.h>
#include<string.h>
#include<limits.h>

using namespace std;

void hpwd(){
    char current[PATH_MAX];
    if(getcwd(current,sizeof(current)) != NULL){
        cout << current << endl;
    }
    else{
        perror("pwd error");
    }
}

void echo(char* args[]){
    string output;
    for(int i = 1; args[i] != NULL; i++){
        output += args[i];
    }
    cout << output << endl;
}

void cd(char* args[], const string& home, string& pwd){
    int arg_count = 0;
    while(args[arg_count] != NULL){
        arg_count++;
    }

    if(arg_count > 2){
        cerr << "too many arguments" << endl;
        return;
    }

    char current[PATH_MAX];
    if(getcwd(current, sizeof(current)) == NULL){
        cerr << "Directory error\n";
        return;
    }

    const char* target = nullptr;

    if(arg_count == 1 || (arg_count > 1 &&(args[1], "~") == 0)){
        target = home.c_str();

    }
    else if(strcmp(args[1], "-") == 0){
        if(pwd.empty()){
            cerr << "cd: OLDPWD not set" << endl;
            return;
        }
        target = pwd.c_str();
        cout << pwd << endl;
    }
    else{
        target = args[1];
    }

    if(chdir(target) != 0){
        perror("cd");
    }
    else{
        pwd = current;
    }
}
