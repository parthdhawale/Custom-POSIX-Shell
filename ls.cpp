#include "commands.h"
#include <iostream>
#include <sys/stat.h>
#include <dirent.h>
#include <pwd.h>
#include <grp.h>
#include <ctime>
#include <unistd.h>
#include <cstring>

using namespace std;

void print_permissions(mode_t mode) {
    cout << ((S_ISDIR(mode)) ? 'd' : '-');
    cout << ((mode & S_IRUSR) ? 'r' : '-');
    cout << ((mode & S_IWUSR) ? 'w' : '-');
    cout << ((mode & S_IXUSR) ? 'x' : '-');
    cout << ((mode & S_IRGRP) ? 'r' : '-');
    cout << ((mode & S_IWGRP) ? 'w' : '-');
    cout << ((mode & S_IXGRP) ? 'x' : '-');
    cout << ((mode & S_IROTH) ? 'r' : '-');
    cout << ((mode & S_IWOTH) ? 'w' : '-');
    cout << ((mode & S_IXOTH) ? 'x' : '-');
}

void ls(char* args[], const string& home) {
    bool show_all = false;
    bool long_format = false;
    string path = "."; 

    for(int i = 1; args[i] != NULL; i++) {
        if(strcmp(args[i], "-a") == 0) show_all = true;
        else if(strcmp(args[i], "-l") == 0) long_format = true;
        else if(strcmp(args[i], "-la") == 0 || strcmp(args[i], "-al") == 0) {
            show_all = true;
            long_format = true;
        }
        else {
            path = args[i]; 
        }
    }

    DIR* dir = opendir(path.c_str());
    if(!dir) {
        perror("ls");
        return;
    }

    struct dirent* entry;
    while((entry = readdir(dir)) != NULL) {
        string name = entry->d_name;

        if(!show_all && name[0] == '.') {
            continue; 
        }

        if(long_format) {
            struct stat st;
            string fullpath = path + "/" + name;
            if(stat(fullpath.c_str(), &st) == -1) {
                perror("stat");
                continue;
            }

            print_permissions(st.st_mode);
            cout << " ";


            cout << st.st_nlink << " ";

            struct passwd *pw = getpwuid(st.st_uid);
            struct group *gr = getgrgid(st.st_gid);
            cout << (pw ? pw->pw_name : "?") << " ";
            cout << (gr ? gr->gr_name : "?") << " ";
            cout << st.st_size << " ";
            char timebuf[80];
            strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", localtime(&st.st_mtime));
            cout << timebuf << " ";

            cout << name << endl;
        }
        else {
            cout << name << "  ";
        }
    }

    if(!long_format) cout << endl;
    closedir(dir);
}
