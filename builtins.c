/*
 * PSEUDOCODE: builtins.c
 * =======================
 * Implementation of built-in shell commands.
 * Builtins are commands executed by the shell itself, not external programs.
 */

#include "shell.h"

/**
 * check_builtin - Check if command is a builtin and return its function
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION check_builtin(info):
 *
 *     // Define builtin lookup table
 *     SET builtins_table = [
 *         { "exit",     builtin_exit },
 *         { "env",      builtin_env },
 *         { "setenv",   builtin_setenv },
 *         { "unsetenv", builtin_unsetenv },
 *         { "cd",       builtin_cd },
 *         { "alias",    builtin_alias },     // Bonus
 *         { "help",     builtin_help },      // Bonus
 *         { "history",  builtin_history },   // Bonus
 *         { NULL,       NULL }               // Terminator
 *     ]
 *
 *     SET command = info.args[0]
 *
 *     // Search through builtin table
 *     FOR each entry in builtins_table:
 *         IF entry.name is NULL:
 *             BREAK  // End of table
 *
 *         IF string_compare(command, entry.name) == 0:
 *             RETURN entry.func  // Return function pointer
 *
 *     // Not a builtin
 *     RETURN NULL
 *
 * END FUNCTION
 *
 * Return: Pointer to builtin function, or NULL if not a builtin
 */

/**
 * builtin_exit - Implement the exit builtin command
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION builtin_exit(info):
 *
 *     DECLARE exit_status as integer
 *
 *     // Check if exit status argument was provided
 *     IF info.args[1] is NOT NULL:
 *
 *         // Convert argument to integer
 *         SET exit_status = string_to_integer(info.args[1])
 *
 *         // Validate the exit status
 *         IF exit_status < 0:
 *             // Illegal number error
 *             CALL error_illegal_number(info)
 *             RETURN 2  // Error status for invalid usage
 *
 *         // Check if conversion was successful (not a valid number)
 *         IF conversion_failed:
 *             CALL error_illegal_number(info)
 *             RETURN 2
 *
 *         SET info.status = exit_status
 *
 *     // Free all allocated resources
 *     CALL free_shell_info(info)
 *
 *     // Exit the shell
 *     exit(info.status)
 *
 * END FUNCTION
 *
 * Return: Does not return (exits the shell)
 */

/**
 * builtin_env - Print environment variables
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION builtin_env(info):
 *
 *     // Check if environment exists
 *     IF info.env is NULL:
 *         RETURN 0
 *
 *     // Print each environment variable
 *     SET index = 0
 *     WHILE info.env[index] is NOT NULL:
 *         PRINT info.env[index]
 *         PRINT newline
 *         INCREMENT index
 *
 *     RETURN 0  // Success
 *
 * END FUNCTION
 *
 * Return: 0 (always succeeds)
 */

/**
 * builtin_help - Display help for builtin commands
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION builtin_help(info):
 *
 *     // If no argument, show general help
 *     IF info.args[1] is NULL:
 *         PRINT "Simple Shell - Help"
 *         PRINT "Available builtin commands:"
 *         PRINT "  exit [status]  - Exit the shell"
 *         PRINT "  env            - Print environment"
 *         PRINT "  setenv VAR VAL - Set environment variable"
 *         PRINT "  unsetenv VAR   - Remove environment variable"
 *         PRINT "  cd [dir]       - Change directory"
 *         PRINT "  help [cmd]     - Show help"
 *         RETURN 0
 *
 *     // Show help for specific command
 *     SET cmd = info.args[1]
 *
 *     IF cmd == "exit":
 *         PRINT "exit: exit [status]"
 *         PRINT "    Exit the shell with optional status code."
 *
 *     ELSE IF cmd == "env":
 *         PRINT "env: env"
 *         PRINT "    Print all environment variables."
 *
 *     ELSE IF cmd == "cd":
 *         PRINT "cd: cd [dir]"
 *         PRINT "    Change current directory to dir."
 *         PRINT "    If no argument, change to HOME."
 *         PRINT "    If dir is -, change to OLDPWD."
 *
 *     ELSE:
 *         PRINT "No help available for: " + cmd
 *
 *     RETURN 0
 *
 * END FUNCTION
 *
 * Return: 0 (always succeeds)
 */

/**
 * is_valid_number - Check if string is a valid positive integer
 * @str: String to check
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION is_valid_number(str):
 *
 *     IF str is NULL OR str is empty:
 *         RETURN FALSE
 *
 *     SET index = 0
 *
 *     // Check for optional leading '+' sign
 *     IF str[0] == '+':
 *         INCREMENT index
 *
 *     // All remaining characters must be digits
 *     WHILE str[index] is NOT '\0':
 *         IF str[index] is NOT a digit (0-9):
 *             RETURN FALSE
 *         INCREMENT index
 *
 *     // Must have at least one digit
 *     IF index == 0 OR (index == 1 AND str[0] == '+'):
 *         RETURN FALSE
 *
 *     RETURN TRUE
 *
 * END FUNCTION
 *
 * Return: 1 if valid number, 0 otherwise
 */

/**
 * string_to_integer - Convert string to integer
 * @str: String to convert
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION string_to_integer(str):
 *
 *     SET result = 0
 *     SET sign = 1
 *     SET index = 0
 *
 *     // Handle optional sign
 *     IF str[0] == '-':
 *         SET sign = -1
 *         INCREMENT index
 *     ELSE IF str[0] == '+':
 *         INCREMENT index
 *
 *     // Convert digits
 *     WHILE str[index] is a digit:
 *         SET result = result * 10 + (str[index] - '0')
 *         
 *         // Check for overflow
 *         IF result > INT_MAX:
 *             RETURN -1  // Error
 *
 *         INCREMENT index
 *
 *     RETURN result * sign
 *
 * END FUNCTION
 *
 * Return: Converted integer value, or -1 on error
 */

