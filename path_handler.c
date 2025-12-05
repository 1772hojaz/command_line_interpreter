/*
 * PSEUDOCODE: path_handler.c
 * ===========================
 * Functions for handling PATH resolution and finding executables.
 * Searches PATH directories to locate commands.
 */

#include "shell.h"

/**
 * find_command_path - Find the full path of a command
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION find_command_path(info):
 *
 *     SET command = info.args[0]
 *
 *     // Step 1: Check if command contains a path separator '/'
 *     IF command contains '/':
 *         // Command is a path (absolute or relative)
 *         IF is_executable(command):
 *             RETURN duplicate_string(command)
 *         ELSE:
 *             RETURN NULL  // File doesn't exist or not executable
 *
 *     // Step 2: Get PATH environment variable
 *     SET path_value = get_env_value(info, "PATH")
 *
 *     IF path_value is NULL OR path_value is empty:
 *         // No PATH set, try current directory
 *         IF is_executable(command):
 *             RETURN duplicate_string(command)
 *         RETURN NULL
 *
 *     // Step 3: Search through PATH directories
 *     SET full_path = search_in_path(command, path_value)
 *
 *     RETURN full_path  // Will be NULL if not found
 *
 * END FUNCTION
 *
 * Return: Full path to command, or NULL if not found
 */

/**
 * search_in_path - Search for command in PATH directories
 * @command: Command name to search for
 * @path: PATH environment variable value
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION search_in_path(command, path):
 *
 *     // Make a copy of PATH (strtok modifies the string)
 *     SET path_copy = duplicate_string(path)
 *     IF path_copy is NULL:
 *         RETURN NULL
 *
 *     // Tokenize PATH by ':'
 *     SET directory = strtok(path_copy, ":")
 *
 *     WHILE directory is NOT NULL:
 *
 *         // Build full path: directory + "/" + command
 *         SET full_path = build_path(directory, command)
 *
 *         IF full_path is NOT NULL:
 *             // Check if file exists and is executable
 *             IF is_executable(full_path):
 *                 FREE path_copy
 *                 RETURN full_path
 *
 *             // Not executable, free and try next
 *             FREE full_path
 *
 *         // Get next directory in PATH
 *         SET directory = strtok(NULL, ":")
 *
 *     END WHILE
 *
 *     // Command not found in any PATH directory
 *     FREE path_copy
 *     RETURN NULL
 *
 * END FUNCTION
 *
 * Return: Full path if found, NULL otherwise
 */

/**
 * build_path - Concatenate directory and command with separator
 * @directory: Directory path
 * @command: Command name
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION build_path(directory, command):
 *
 *     IF directory is NULL OR command is NULL:
 *         RETURN NULL
 *
 *     // Calculate required length
 *     SET dir_len = string_length(directory)
 *     SET cmd_len = string_length(command)
 *     SET total_len = dir_len + 1 + cmd_len + 1  // +1 for '/', +1 for '\0'
 *
 *     // Handle case where directory ends with '/'
 *     IF directory[dir_len - 1] == '/':
 *         SET total_len = total_len - 1  // No need for extra '/'
 *
 *     // Allocate memory for full path
 *     SET full_path = allocate(total_len)
 *     IF full_path is NULL:
 *         RETURN NULL
 *
 *     // Build the path
 *     COPY directory to full_path
 *
 *     IF directory does NOT end with '/':
 *         APPEND '/' to full_path
 *
 *     APPEND command to full_path
 *
 *     RETURN full_path
 *
 * END FUNCTION
 *
 * Return: Concatenated path string, or NULL on failure
 */

/**
 * is_executable - Check if a file exists and is executable
 * @path: Path to the file
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION is_executable(path):
 *
 *     IF path is NULL:
 *         RETURN FALSE
 *
 *     DECLARE file_stat as struct stat
 *
 *     // Check if file exists
 *     IF stat(path, &file_stat) == -1:
 *         RETURN FALSE  // File doesn't exist
 *
 *     // Check if it's a regular file (not directory)
 *     IF S_ISREG(file_stat.st_mode) is FALSE:
 *         RETURN FALSE
 *
 *     // Check if file is executable
 *     // access() checks permissions for the calling process
 *     IF access(path, X_OK) == 0:
 *         RETURN TRUE
 *
 *     RETURN FALSE
 *
 * END FUNCTION
 *
 * Return: 1 if executable, 0 otherwise
 */

/**
 * is_directory - Check if a path is a directory
 * @path: Path to check
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION is_directory(path):
 *
 *     DECLARE file_stat as struct stat
 *
 *     IF stat(path, &file_stat) == -1:
 *         RETURN FALSE
 *
 *     IF S_ISDIR(file_stat.st_mode):
 *         RETURN TRUE
 *
 *     RETURN FALSE
 *
 * END FUNCTION
 *
 * Return: 1 if directory, 0 otherwise
 */

/**
 * contains_slash - Check if string contains a slash character
 * @str: String to check
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION contains_slash(str):
 *
 *     IF str is NULL:
 *         RETURN FALSE
 *
 *     FOR each character in str:
 *         IF character == '/':
 *             RETURN TRUE
 *
 *     RETURN FALSE
 *
 * END FUNCTION
 *
 * Return: 1 if contains slash, 0 otherwise
 */

/**
 * get_path_directories - Split PATH into array of directories
 * @path: PATH environment variable value
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION get_path_directories(path):
 *
 *     // Count number of directories (colons + 1)
 *     SET count = 1
 *     FOR each character in path:
 *         IF character == ':':
 *             INCREMENT count
 *
 *     // Allocate array for directories
 *     SET dirs = allocate((count + 1) * sizeof(char *))
 *
 *     // Split PATH by ':'
 *     SET path_copy = duplicate_string(path)
 *     SET index = 0
 *     SET token = strtok(path_copy, ":")
 *
 *     WHILE token is NOT NULL:
 *         SET dirs[index] = duplicate_string(token)
 *         INCREMENT index
 *         SET token = strtok(NULL, ":")
 *
 *     SET dirs[index] = NULL
 *     FREE path_copy
 *
 *     RETURN dirs
 *
 * END FUNCTION
 *
 * Return: NULL-terminated array of directory strings
 */

