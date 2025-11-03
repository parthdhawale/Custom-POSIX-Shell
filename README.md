Roll no : 2025202038

#File Structure
main.cpp        Entry point of the shell
commands.h      Header file with function declarations
cd.cpp          Implementation of cd command, echo command, pwd command
ls.cpp          Implementation of ls command
pinfo.cpp       Implementation of pinfo command
search.cpp      Implementation of search command
io.cpp          I/O redirection handler
pipeline.cpp    Pipeline handling
history.cpp     History handling
Makefile        Compilation rules
README.md       Documentation


Prerequisites
#Install the following libraries

sudo apt-get install build-essential libreadline-dev

use `make` to use the given Makefile which will compile all the .cpp files in the directory and generate executable shell

To run the shell use ./shell command 

#Built-in Commands

Spwd
Prints the current working directory.
Example: pwd

cd <dir>
Changes the current directory.
Supports:

cd → go to home directory

cd ~ → go to home directory

cd - → go to previous directory
Example: cd Documents

echo <args>
Prints arguments exactly as given (supports spaces and tabs).
Example: echo Hello World

ls
Lists files in the current directory.
Example: ls

ls -a
Shows hidden files (starting with .).
Example: ls -a

ls -l
Shows long format listing (permissions, owner, size, date).
Example: ls -l

ls -al / ls -la
Combination of -a and -l.
Example: ls -al

history
Shows the last 20 commands entered in this shell.
Example: history

pinfo [pid]
Shows information about a process.
If no pid is given, shows info about the current shell.
Displays: pid, status, memory usage, and executable path.
Example: pinfo 12345

search <filename>
Recursively searches for a file in the current directory and subdirectories.
Prints True if found, else False.
Example: search main.cpp

exit
Exits the shell.
Example: exit
