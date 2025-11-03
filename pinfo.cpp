#include "commands.h"
#include <iostream>
#include <vector>
#include <string>
#include <unistd.h>
#include <limits.h>
#include <fcntl.h>
#include <cstring>
#include <cstdlib>

using namespace std;

extern vector<pid_t> zombie;

string display_path(const string& path, const string& home) {
    if (path.rfind(home, 0) == 0) {
        return "~" + path.substr(home.length());
    }
    return path;
}

void pinfo(char* args[], const string& home) {
    pid_t pid;


    if (args[1] == NULL) {
        pid = getpid();
    } else {
        pid = stoi(args[1]);
    }

    cout << "pid -- " << pid << endl;

    for(int i = 0; i < zombie.size(); i++){
    if(pid == zombie[i]){
        cout << "Process status -- {Z}\n";
        cout << "Executable Path -- [terminated]\n";
        return;
        }
    }


    string stat_path = "/proc/" + to_string(pid) + "/stat";
    int fd = open(stat_path.c_str(), O_RDONLY);
    if (fd < 0) {
        perror("open stat");
        cout << "Process not found!\n";
        return;
    }

    char buffer[4096];
    ssize_t bytes = read(fd, buffer, sizeof(buffer) - 1);
    close(fd);

    if (bytes <= 0) {
        perror("read stat");
        return;
    }

    buffer[bytes] = '\0';
    string content(buffer);

    vector<string> tokens;
    char* tok = strtok(buffer, " ");
    while (tok != NULL) {
        tokens.push_back(tok);
        tok = strtok(NULL, " ");
    }

    if (tokens.size() < 23) { 
        cerr << "stat format error\n";
        return;
    }

    string state = tokens[2];
    int tpgid = stoi(tokens[7]);
    long long vsize = stoll(tokens[22]);



    cout << "Process status -- {" << state;
    if (pid == tpgid) {
        cout << "+";
    }
    cout << "}" << endl;

    cout << "Memory -- " << vsize << " {Virtual memory}" << endl;


    string link_path = "/proc/" + to_string(pid) + "/exe";
    char exe_path[PATH_MAX];
    ssize_t len = readlink(link_path.c_str(), exe_path, sizeof(exe_path) - 1);

    if (len != -1) {
        exe_path[len] = '\0';
        cout << "Executable Path -- " << display_path(exe_path, home) << endl;
    } else {
        cout << "Executable Path -- not found\n";
    }
}
