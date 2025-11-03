#ifndef COMMANDS_H
#define COMMANDS_H

#include<string>
#include<vector>
using namespace std;

const int MAX_ARGS = 64;

void hpwd();
void echo(char* args[]);
void cd(char* args[], const string& shell_home, string& pwd);
void ls(char* args[], const string& home);
void history(char* args[], const vector<string>& history_list);
void lhistory(vector<string>& history_list, const string& home);
void save_history(const vector<string>& history_list, const string& home);
void pinfo(char* args[], const string& home);
void search(char* args[]);
void io_command(char* args[]);
void pipeline(char* input_line);

#endif