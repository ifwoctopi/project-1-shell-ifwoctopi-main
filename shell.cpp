/**
 * Simple Shell Implementation
 * Operating Systems - Project 1
 *
 * Student Name: Staci Tranquille
 * Student ID: 950523925
 */

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstring>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <cstdlib>
#include <cerrno>

using namespace std;

// Function declarations
vector<string> parseCommand(const string &input);
bool isBuiltIn(const string &cmd);
void executeBuiltIn(const vector<string> &args);
void executeCommand(const vector<string> &args);
bool hasPipe(const vector<string> &args);
bool hasRedirection(const vector<string> &args);
bool hasBackground(const vector<string> &args);
void executePipedCommands(const vector<string> &args);
void executeWithRedirection(const vector<string> &args);
void setupSignalHandlers();

int main()
{
    string input;

    // Setup signal handlers (for Phase 2)
    setupSignalHandlers();

    while (true)
    {
        cout << "myshell> ";
        cout.flush();

        if (!getline(cin, input))
        {
            // Handle Ctrl+D (EOF)
            break;
        }

        if (input.empty())
        {
            continue;
        }

        vector<string> tokens = parseCommand(input);

        if (tokens.empty())
        {
            continue;
        }

        // Check for built-in commands
        if (isBuiltIn(tokens[0]))
        {
            executeBuiltIn(tokens);
        }
        // Phase 2: Check for pipes
        else if (hasPipe(tokens))
        {
            executePipedCommands(tokens);
        }
        // Phase 2: Check for redirection or background
        else if (hasRedirection(tokens) || hasBackground(tokens))
        {
            executeWithRedirection(tokens);
        }
        // Phase 1: Basic command execution
        else
        {
            executeCommand(tokens);
        }
    }

    cout << endl;
    return 0;
}

/**
 * PHASE 1 - CHECKPOINT REQUIRED
 * Parse input string into vector of tokens (space-separated)
 * Example: "ls -la /tmp" -> ["ls", "-la", "/tmp"]
 *
 * HINTS:
 * - Use stringstream to split by spaces
 * - Or use string::find() and string::substr()
 * - Handle multiple spaces between tokens
 *
 * AI ASSISTANCE: [Document any AI help here]
 */
vector<string> parseCommand(const string &input)
{
    vector<string> tokens;
    string word;

    stringstream iss(input);
    while (iss >> word)
    {
        tokens.push_back(word);
    }

    /* Testing: Prints elements in vector
    for (const auto &element : tokens)
    {
        cout << element << endl;
    }
    */

    return tokens;
}

/**
 * PHASE 1 - CHECKPOINT REQUIRED
 * Check if command is a built-in (exit, cd)
 *
 * AI ASSISTANCE: [Document any AI help here]
 */
bool isBuiltIn(const string &cmd)
{
    if (cmd == "cd" || cmd == "exit")
    {
        cout << "is a command" << endl;
        return true;
    }

    cout << "no command" << endl;
    return false;
}

/**
 * PHASE 1 - CHECKPOINT REQUIRED
 * Handle built-in commands:
 * - exit: terminate the shell
 * - cd: change directory (use chdir() system call)
 *
 * HINTS:
 * - For cd: handle "cd" alone (go to HOME) and "cd <directory>"
 * - Use chdir() and check return value for errors
 * - For exit: just call exit(0)
 *
 * AI ASSISTANCE: [Document any AI help here]
 */
void executeBuiltIn(const vector<string> &args)
{
    // Storing command and path
    string cmd = args[0];

    if (cmd == "cd")
    {
        if (args.size() == 1)
        { // Home Directory by default

            const char *home_dir = getenv("HOME"); // Accessing Home directory through environment variables
            cout << home_dir << endl;
            if (chdir(home_dir) < 0)
            { // chdir returns -1 on error

                cerr << "Cannot change directory to Home: " << strerror(errno) << endl;
            }
            else
            {
                cout << "Directory changed to Home: " << home_dir << endl;
            }
        }

        else
        {
            // Change to requested directory
            if (chdir(args[1].c_str()) < 0)
            {
                cerr << "Cannot change directory: " << args[1] << strerror(errno) << endl;
            }
            else
            {
                cout << "Directory changed to: " << args[1] << endl;
            }
        }
    }
    else if (cmd == "exit")
    {
        exit(0); // Exit program successfully
    }
}

/**
 * PHASE 1 - CHECKPOINT REQUIRED
 * Execute external command using fork/exec
 *
 * HINTS:
 * - fork() creates a child process
 * - In child: use execvp() to run the command
 * - In parent: use waitpid() to wait for child
 * - Convert vector<string> to char** for execvp
 * - Handle "command not found" error
 *
 * SYSTEM CALLS NEEDED:
 * - fork()
 * - execvp()
 * - waitpid()
 *
 * AI ASSISTANCE: [Document any AI help here]
 * USED CHATGPT FOR ASSISTANCE UNDERSTANDING FORK(),EXECVP()
 * AND WAITPID() USAGE
 */
void executeCommand(const vector<string> &args)
{

    vector<char *> argv;
    for (const auto &s : args)
    {
        argv.push_back(const_cast<char *>(s.c_str()));
    }
    argv.push_back(nullptr);

    pid_t p = fork();
    if (p < 0)
    {
        perror("Fork Failed");
        exit(1);
    }
    if (p == 0) // Child process
    {
        execvp(argv[0], argv.data());
        perror("Execvp failed");
        exit(1);
    }
    else
    {

        int status;
        pid_t wpid = waitpid(p, &status, 0);

        if (wpid == -1)
        {
            perror("waitpid failed");
            exit(1);
        }

        if (WIFEXITED(status))
        {
            std::cout << "Child exited with code " << WEXITSTATUS(status) << "\n";
        }
        else if (WIFSIGNALED(status))
        {
            std::cout << "Child killed by signal " << WTERMSIG(status) << "\n";
        }
    }
}

/**
 * PHASE 2 - FINAL REQUIRED
 * Check if command contains a pipe (|)
 *
 * AI ASSISTANCE: [Document any AI help here]
 */
bool hasPipe(const vector<string> &args)
{
    // TODO: Check for pipe symbol
    // YOUR CODE HERE

    return false;
}

/**
 * PHASE 2 - FINAL REQUIRED
 * Check if command contains redirection (>, <, >>)
 *
 * AI ASSISTANCE: [Document any AI help here]
 */
bool hasRedirection(const vector<string> &args)
{
    // TODO: Check for redirection symbols
    // YOUR CODE HERE

    return false;
}

/**
 * PHASE 2 - FINAL REQUIRED
 * Check if command should run in background (&)
 *
 * AI ASSISTANCE: [Document any AI help here]
 */
bool hasBackground(const vector<string> &args)
{
    // TODO: Check for & symbol
    // YOUR CODE HERE

    return false;
}

/**
 * PHASE 2 - FINAL REQUIRED
 * Execute commands with pipes
 * Example: "ls | grep txt" -> run ls, pipe output to grep
 *
 * HINTS:
 * - Split args at pipe symbol
 * - Create pipe with pipe() system call
 * - Fork for each command
 * - Use dup2() to redirect stdin/stdout
 * - Close unused pipe ends
 *
 * SYSTEM CALLS NEEDED:
 * - pipe()
 * - fork()
 * - dup2()
 * - close()
 * - execvp()
 * - waitpid()
 *
 * AI ASSISTANCE: [Document any AI help here]
 */
void executePipedCommands(const vector<string> &args)
{
    // TODO: Implement piping
    // YOUR CODE HERE
}

/**
 * PHASE 2 - FINAL REQUIRED
 * Execute command with redirection and/or background
 *
 * Handle:
 * - Input redirection: cmd < file
 * - Output redirection: cmd > file
 * - Append redirection: cmd >> file
 * - Background execution: cmd &
 *
 * HINTS:
 * - Use open() with appropriate flags
 * - Use dup2() to redirect file descriptors
 * - For background: don't call waitpid() immediately
 *
 * SYSTEM CALLS NEEDED:
 * - open()
 * - dup2()
 * - close()
 * - fork()
 * - execvp()
 * - waitpid() (only if not background)
 *
 * AI ASSISTANCE: [Document any AI help here]
 */
void executeWithRedirection(const vector<string> &args)
{
    // TODO: Implement redirection and background execution
    // YOUR CODE HERE
}

/**
 * PHASE 2 - FINAL REQUIRED
 * Setup signal handlers so Ctrl+C doesn't kill the shell
 *
 * HINTS:
 * - Use signal() or sigaction()
 * - Catch SIGINT (Ctrl+C)
 * - Shell should continue running, but child processes can be interrupted
 *
 * AI ASSISTANCE: [Document any AI help here]
 */
void setupSignalHandlers()
{
    // TODO: Implement signal handling
    // YOUR CODE HERE
}
