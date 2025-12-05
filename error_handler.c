/*
 * PSEUDOCODE: error_handler.c
 * ============================
 * Error handling and error message printing functions.
 * All errors are printed to stderr.
 */

#include "shell.h"

/**
 * print_error - Print formatted error message
 * @info: Pointer to shell info structure
 * @error_msg: Specific error message
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION print_error(info, error_msg):
 *
 *     // Error format: "program_name: line_number: command: message\n"
 *
 *     // Print program name
 *     print_string_fd(info.program_name, STDERR_FILENO)
 *     print_string_fd(": ", STDERR_FILENO)
 *
 *     // Print line number
 *     print_number_fd(info.line_count, STDERR_FILENO)
 *     print_string_fd(": ", STDERR_FILENO)
 *
 *     // Print command name
 *     print_string_fd(info.args[0], STDERR_FILENO)
 *     print_string_fd(": ", STDERR_FILENO)
 *
 *     // Print error message
 *     print_string_fd(error_msg, STDERR_FILENO)
 *     print_string_fd("\n", STDERR_FILENO)
 *
 * END FUNCTION
 */

/**
 * error_not_found - Print "not found" error
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION error_not_found(info):
 *
 *     print_error(info, "not found")
 *
 * END FUNCTION
 */

/**
 * error_permission_denied - Print permission denied error
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION error_permission_denied(info):
 *
 *     print_error(info, "Permission denied")
 *
 * END FUNCTION
 */

/**
 * error_illegal_number - Print illegal number error for exit
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION error_illegal_number(info):
 *
 *     // Print: "program: line: exit: Illegal number: arg"
 *
 *     print_string_fd(info.program_name, STDERR_FILENO)
 *     print_string_fd(": ", STDERR_FILENO)
 *     print_number_fd(info.line_count, STDERR_FILENO)
 *     print_string_fd(": exit: Illegal number: ", STDERR_FILENO)
 *     print_string_fd(info.args[1], STDERR_FILENO)
 *     print_string_fd("\n", STDERR_FILENO)
 *
 * END FUNCTION
 */

/**
 * error_cant_cd - Print cd error
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION error_cant_cd(info):
 *
 *     // Print: "program: line: cd: can't cd to directory"
 *
 *     print_string_fd(info.program_name, STDERR_FILENO)
 *     print_string_fd(": ", STDERR_FILENO)
 *     print_number_fd(info.line_count, STDERR_FILENO)
 *     print_string_fd(": cd: can't cd to ", STDERR_FILENO)
 *     print_string_fd(info.args[1], STDERR_FILENO)
 *     print_string_fd("\n", STDERR_FILENO)
 *
 * END FUNCTION
 */

/**
 * print_string_fd - Print string to file descriptor
 * @str: String to print
 * @fd: File descriptor
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION print_string_fd(str, fd):
 *
 *     IF str is NULL:
 *         RETURN
 *
 *     SET length = _strlen(str)
 *     write(fd, str, length)
 *
 * END FUNCTION
 */

/**
 * print_char_fd - Print character to file descriptor
 * @c: Character to print
 * @fd: File descriptor
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION print_char_fd(c, fd):
 *
 *     write(fd, &c, 1)
 *
 * END FUNCTION
 */

/**
 * print_number_fd - Print integer to file descriptor
 * @num: Number to print
 * @fd: File descriptor
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION print_number_fd(num, fd):
 *
 *     DECLARE buffer[20] as char
 *
 *     // Handle negative numbers
 *     IF num < 0:
 *         print_char_fd('-', fd)
 *         SET num = -num
 *
 *     // Handle zero
 *     IF num == 0:
 *         print_char_fd('0', fd)
 *         RETURN
 *
 *     // Convert to string (reverse order)
 *     SET index = 0
 *     WHILE num > 0:
 *         SET buffer[index] = (num % 10) + '0'
 *         SET num = num / 10
 *         INCREMENT index
 *
 *     // Print in correct order
 *     WHILE index > 0:
 *         DECREMENT index
 *         print_char_fd(buffer[index], fd)
 *
 * END FUNCTION
 */

/**
 * error_env_not_set - Print environment variable not set error
 * @info: Pointer to shell info structure
 * @var_name: Name of the variable
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION error_env_not_set(info, var_name):
 *
 *     print_string_fd(info.program_name, STDERR_FILENO)
 *     print_string_fd(": ", STDERR_FILENO)
 *     print_string_fd(var_name, STDERR_FILENO)
 *     print_string_fd(" not set\n", STDERR_FILENO)
 *
 * END FUNCTION
 */

/**
 * error_syntax - Print syntax error
 * @info: Pointer to shell info structure
 * @token: Token that caused the error
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION error_syntax(info, token):
 *
 *     print_string_fd(info.program_name, STDERR_FILENO)
 *     print_string_fd(": ", STDERR_FILENO)
 *     print_number_fd(info.line_count, STDERR_FILENO)
 *     print_string_fd(": Syntax error: \"", STDERR_FILENO)
 *     print_string_fd(token, STDERR_FILENO)
 *     print_string_fd("\" unexpected\n", STDERR_FILENO)
 *
 * END FUNCTION
 */

