#include "commands.h"
#include<iostream>
#include<string>
#include<cstring>
#include<dirent.h>
#include<sys/stat.h>
#include<unistd.h>

using namespace std;

bool recSearch(const string& base, const string& target){
    DIR* dir = opendir(base.c_str());
    if(dir == NULL){
        return false;
    }

    struct dirent* entry;
    while((entry = readdir(dir)) != NULL){
        string entryname = entry->d_name;
        if(entryname == target){
        closedir(dir);
        return true;
        }

        if(entry->d_type == DT_DIR && entryname != "." && entryname != ".."){
            string next = base + "/" + entryname;

            if(recSearch(next, target)){
                closedir(dir);
                return true;
            }
        }

    }

    closedir(dir);
    return false;
}


void search(char* args[]){
    if(args[1] == NULL){
        cerr << "Incorrect agruments" << endl;
        return;

    }

    string target = args[1];

    bool found  = recSearch(".", target);

    if(found){
        cout << "True\n";
    }
    else{
        cout << "False\n";
    }

}