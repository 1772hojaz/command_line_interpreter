#ifndef SHELL_H
#define SHELL_H

/*
 * PSEUDOCODE: Main Header File
 * =============================
 * This file contains all the includes, macros, structs, and function
 * prototypes needed throughout the shell project.
 */

/* ==================== INCLUDES ==================== */
/*
 * Include standard libraries:
 * - stdio.h    : for printf, getline, perror
 * - stdlib.h   : for malloc, free, exit, getenv
 * - unistd.h   : for fork, execve, access, chdir, getcwd
 * - string.h   : for string manipulation functions
 * - sys/types.h: for pid_t, size_t
 * - sys/wait.h : for wait, waitpid
 * - sys/stat.h : for stat
 * - errno.h    : for errno
 * - signal.h   : for signal handling
 */

/* ==================== MACROS ==================== */
/*
 * BUFFER_SIZE: Size of the read buffer (e.g., 1024)
 * PROMPT: The shell prompt string (e.g., "($) ")
 * SUCCESS: Return value for success (0)
 * FAILURE: Return value for failure (-1)
 */

/* ==================== STRUCTS ==================== */

/**
 * struct shell_info - Contains all shell state information
 * @argv: Array of arguments from command line
 * @input: User input string
 * @args: Parsed array of arguments
 * @cmd_path: Full path of the command to execute
 * @line_count: Current line/command count
 * @env: Copy of the environment variables
 * @status: Exit status of the last executed command
 * @interactive: Flag indicating if shell is in interactive mode
 *
 * Description: Main structure to hold shell state and pass
 *              information between functions
 */

/**
 * struct builtin - Maps builtin command name to its function
 * @name: Name of the builtin command (e.g., "exit", "cd")
 * @func: Pointer to the function that handles this builtin
 *
 * Description: Used to create a lookup table for builtin commands
 */

/* ==================== FUNCTION PROTOTYPES ==================== */

/* ----- main.c ----- */
/*
 * main(argc, argv, env):
 *   Entry point of the shell program
 *   Initialize shell info struct
 *   Call the main shell loop
 *   Return exit status
 */

/* ----- shell_loop.c ----- */
/*
 * shell_loop(info):
 *   Main loop of the shell
 *   WHILE true:
 *     IF interactive mode: print prompt
 *     Read input from user
 *     IF end of file (Ctrl+D): break
 *     Parse the input into tokens
 *     IF input is empty: continue
 *     Check if command is a builtin
 *     IF builtin: execute builtin
 *     ELSE: execute external command
 *     Free allocated memory
 *   Return last status
 */

/* ----- input_handler.c ----- */
/*
 * read_input(info):
 *   Read a line from stdin using getline
 *   Remove trailing newline if present
 *   Handle comments (ignore text after #)
 *   Return the input string or NULL on EOF
 *
 * handle_signal(sig):
 *   Signal handler for SIGINT (Ctrl+C)
 *   Print newline and prompt
 *   Do NOT exit the shell
 */

/* ----- tokenizer.c ----- */
/*
 * tokenize_input(input, delimiter):
 *   Split input string into array of tokens
 *   ALLOCATE memory for tokens array
 *   FOR each token in input (split by delimiter):
 *     Store token in array
 *     Increment count
 *   Add NULL terminator to array
 *   Return tokens array
 *
 * count_tokens(input, delimiter):
 *   Count number of tokens in input
 *   Return count
 */

/* ----- executor.c ----- */
/*
 * execute_command(info):
 *   Fork a child process
 *   IF in child process:
 *     Execute command using execve
 *     IF execve fails: print error and exit
 *   ELSE (parent process):
 *     Wait for child to complete
 *     Get exit status from child
 *   Return status
 *
 * fork_and_execute(cmd_path, args, env):
 *   Create child process with fork()
 *   In child: call execve with command path and arguments
 *   In parent: wait for child and return status
 */

/* ----- path_handler.c ----- */
/*
 * find_command_path(info):
 *   IF command contains '/': check if file exists and is executable
 *   ELSE:
 *     Get PATH from environment
 *     Split PATH into directories
 *     FOR each directory in PATH:
 *       Concatenate directory + "/" + command
 *       IF file exists and is executable:
 *         Return full path
 *     Return NULL if not found
 *
 * is_executable(path):
 *   Use stat() to check if file exists
 *   Check if file has execute permission
 *   Return 1 if executable, 0 otherwise
 *
 * build_path(directory, command):
 *   Concatenate directory and command with '/'
 *   Return the full path string
 */

/* ----- builtins.c ----- */
/*
 * check_builtin(info):
 *   FOR each entry in builtins table:
 *     IF command matches builtin name:
 *       Return pointer to builtin function
 *   Return NULL if not a builtin
 *
 * builtin_exit(info):
 *   IF argument provided:
 *     Parse exit status from argument
 *     Validate it's a valid number
 *   Free all allocated memory
 *   Exit with status
 *
 * builtin_env(info):
 *   FOR each variable in environment:
 *     Print variable to stdout
 *   Return 0 (success)
 */

/* ----- builtins_extra.c ----- */
/*
 * builtin_cd(info):
 *   IF no argument: change to HOME directory
 *   ELSE IF argument is "-": change to OLDPWD
 *   ELSE: change to specified directory
 *   Update PWD and OLDPWD environment variables
 *   Return 0 on success, 1 on failure
 *
 * builtin_setenv(info):
 *   Validate arguments (need exactly 2)
 *   Set or update environment variable
 *   Return 0 on success, 1 on failure
 *
 * builtin_unsetenv(info):
 *   Validate arguments (need exactly 1)
 *   Remove environment variable
 *   Return 0 on success, 1 on failure
 */

/* ----- env_handler.c ----- */
/*
 * get_env_value(info, name):
 *   Search through environment array
 *   FOR each env variable:
 *     IF variable name matches:
 *       Return pointer to value (after '=')
 *   Return NULL if not found
 *
 * set_env_value(info, name, value):
 *   Build new "NAME=VALUE" string
 *   IF variable exists: replace it
 *   ELSE: add to environment array
 *   Return 0 on success
 *
 * unset_env_value(info, name):
 *   Find variable in environment array
 *   IF found: remove and shift remaining variables
 *   Return 0 on success, 1 if not found
 *
 * copy_environment(env):
 *   Allocate new array for environment copy
 *   Copy all environment strings
 *   Return new environment array
 */

/* ----- string_utils.c ----- */
/*
 * _strlen(str):
 *   Calculate length of string
 *   Return length
 *
 * _strcmp(s1, s2):
 *   Compare two strings character by character
 *   Return difference or 0 if equal
 *
 * _strcpy(dest, src):
 *   Copy src string to dest
 *   Return pointer to dest
 *
 * _strdup(str):
 *   Allocate memory and duplicate string
 *   Return pointer to new string
 *
 * _strcat(dest, src):
 *   Concatenate src to end of dest
 *   Return pointer to dest
 *
 * _strncmp(s1, s2, n):
 *   Compare first n characters of two strings
 *   Return difference or 0 if equal
 *
 * starts_with(haystack, needle):
 *   Check if haystack starts with needle
 *   Return pointer to rest of haystack or NULL
 */

/* ----- memory_utils.c ----- */
/*
 * _realloc(ptr, old_size, new_size):
 *   Reallocate memory block
 *   Copy old data to new block
 *   Free old block
 *   Return pointer to new block
 *
 * free_string_array(arr):
 *   FOR each string in array:
 *     Free the string
 *   Free the array itself
 *
 * free_shell_info(info):
 *   Free all dynamically allocated members
 *   Reset pointers to NULL
 *
 * _memset(s, b, n):
 *   Fill memory with constant byte
 *   Return pointer to memory area
 */

/* ----- error_handler.c ----- */
/*
 * print_error(info, error_type):
 *   Build error message based on type
 *   Print to stderr in format: "program: line: command: message"
 *   
 * error_not_found(info):
 *   Print "command not found" error
 *
 * error_permission_denied(info):
 *   Print "Permission denied" error
 *
 * error_illegal_number(info):
 *   Print "Illegal number" error for exit builtin
 *
 * print_string_fd(str, fd):
 *   Write string to specified file descriptor
 */

#endif /* SHELL_H */

