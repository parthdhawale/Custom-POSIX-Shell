#include "commands.h"
#include<iostream>
#include<fstream>
#include<vector>
#include<string>

using namespace std;

void lhistory(vector<string>& hlist, const string& home){
    ifstream historyf(home+"./shell_history");
    if(!historyf.is_open()){
        return;
    }

    string line;

    while(getline(historyf, line)){
        if(!line.empty()){
            hlist.push_back(line);
        }
    }

    if(hlist.size() > 20){
        hlist.erase(hlist.begin(), hlist.begin() + (hlist.size() - 20));
    }
    historyf.close();
}

void save_history(const vector<string>& hlist, const string home){
    ofstream historyf(home+"./shell_history", ios::trunc);
    if(!historyf.is_open()){
        cerr << "could not open the history file\n";
    }

    for(const auto& command : hlist){
        historyf << command << endl;
    }

    historyf.close();

}

void history(char* args[], const vector<string>& hlist){
    int num = 10;
    if(args[1] != NULL){
        int req_num = stoi(args[1]);
        if(req_num >= 0 && req_num <= 20){
            num = req_num;
        }
        else if(req_num > 20){
            num = 20;
        }
    }

    int start_index = 0;
    if(hlist.size() > num){
        start_index = hlist.size() - num;
    }

    for(int i = start_index; i < hlist.size(); i++){
        cout << hlist[i] << endl;
    }
}