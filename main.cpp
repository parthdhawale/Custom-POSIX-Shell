#include "commands.h"
#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <vector>
#include <pwd.h>
#include <limits.h>
#include <cstring>
#include <signal.h>

using namespace std;

pid_t foreground = -1;

vector<pid_t> zombie;

void sigint(int sig) {
    if (foreground > 0) {
        kill(foreground, SIGINT);
    }
}

void sigtstp(int sig) {
    if (foreground > 0) {
        kill(foreground, SIGTSTP);
    }
}


void sigchld(int sig) {
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        zombie.push_back(pid);
        fprintf(stderr, "Process %d exited\n", pid);
    }
}

string get_prompt(const string& shell_home) {
    string username = "user";
    uid_t user_id = getuid();
    struct passwd* user_entry = getpwuid(user_id);
    if (user_entry != NULL) {
        username = user_entry->pw_name;
    }

    string system_name = "system";
    char hostname[HOST_NAME_MAX];
    if (gethostname(hostname, HOST_NAME_MAX) == 0) {
        system_name = hostname;
    }

    string display_dir;
    char curr_dir_str[PATH_MAX];
    if (getcwd(curr_dir_str, PATH_MAX) != NULL) {
        string curr_dir = curr_dir_str;
        if (curr_dir == shell_home) {
            display_dir = "~";
        } else if (curr_dir.rfind(shell_home, 0) == 0) {
            display_dir = "~" + curr_dir.substr(shell_home.length());
        } else {
            display_dir = curr_dir;
        }
    } else {
        perror("getcwd() error");
        display_dir = "unknown";
    }

    return "\033[32m<" + username + "@" + system_name + ":" + display_dir + ">\033[0m ";
}

int main() {
    char dir[PATH_MAX];
    if (getcwd(dir, PATH_MAX) == NULL) {
        perror("Failed to load directory");
        return 1;
    }

    const string home = dir;
    string pwd;
    vector<string> history_list;
    lhistory(history_list, home);

    signal(SIGINT, sigint);
    signal(SIGTSTP, sigtstp);
    signal(SIGCHLD, sigchld);

    while (1) {
        string prompt = get_prompt(home);
        char* input = readline(prompt.c_str());
        if (!input) { 
            cout << endl;
            break;
        }

        string input_line(input);
        free(input);

        if (input_line.empty()) continue;

        add_history(input_line.c_str());     
        history_list.push_back(input_line);   
        if (history_list.size() > 20) {
            history_list.erase(history_list.begin());
        }

        vector<char> input_str(input_line.begin(), input_line.end());
        input_str.push_back('\0');

        char* args[128];
        int arg_count = 0;
        char* token = strtok(input_str.data(), " \t\n");
        while (token && arg_count < 127) {
            args[arg_count++] = token;
            token = strtok(NULL, " \t\n");
        }
        args[arg_count] = NULL;
        if (arg_count == 0) continue;

        if(strchr(input_line.c_str(), '|')){
            vector<char> temp(input_line.begin(), input_line.end());
            temp.push_back('\0');
            pipeline(temp.data());
            continue;
        }

        bool background = false;
        if (strcmp(args[arg_count - 1], "&") == 0) {
            background = true;
            args[arg_count - 1] = NULL;
            arg_count--;
        }

        bool has_redirection = false;
        for (int i = 0; i < arg_count; i++) {
            if (args[i] &&
                (strcmp(args[i], "<") == 0 || strcmp(args[i], ">") == 0 || strcmp(args[i], ">>") == 0)) {
                has_redirection = true;
                break;
            }
        }
        if (has_redirection) {
            io_command(args);
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            break;
        } else if (strcmp(args[0], "pwd") == 0) {
            hpwd();
        } else if (strcmp(args[0], "echo") == 0) {
            echo(args);
        } else if (strcmp(args[0], "cd") == 0) {
            cd(args, home, pwd);
        } else if (strcmp(args[0], "history") == 0) {
            history(args, history_list);
        } else if (strcmp(args[0], "ls") == 0) {
            ls(args, home);
        } else if (strcmp(args[0], "pinfo") == 0) {
            pinfo(args, home);
        } else if (strcmp(args[0], "search") == 0) {
            search(args);
        } else {
            pid_t pid = fork();
            if (pid == 0) {
                signal(SIGINT, SIG_DFL);
                signal(SIGTSTP, SIG_DFL);
                execvp(args[0], args);
                perror("execvp");
                exit(EXIT_FAILURE);
            } else if (pid > 0) {
                if (background) {
                    cout << "[" << pid << "] running in background" << endl;
                } else {
                    foreground = pid;
                    int status;
                    waitpid(pid, &status, WUNTRACED);
                    foreground = -1;
                }
            } else {
                perror("fork");
            }
        }
    }

    cout << "Exiting shell" << endl;
    return 0;
}
