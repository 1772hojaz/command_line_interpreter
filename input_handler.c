/*
 * PSEUDOCODE: input_handler.c
 * ============================
 * Functions for reading and handling user input.
 * Includes signal handling for Ctrl+C.
 */

#include "shell.h"

/**
 * read_input - Read a line of input from stdin
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION read_input(info):
 *
 *     DECLARE line as pointer to char, initialized to NULL
 *     DECLARE buffer_size as size_t, initialized to 0
 *     DECLARE chars_read as ssize_t
 *
 *     // Use getline to read input
 *     // getline automatically allocates memory
 *     SET chars_read = getline(&line, &buffer_size, stdin)
 *
 *     // Check for EOF or error
 *     IF chars_read == -1:
 *         FREE line  // getline may have allocated memory
 *         RETURN NULL
 *
 *     // Remove trailing newline character
 *     IF chars_read > 0 AND line[chars_read - 1] == '\n':
 *         SET line[chars_read - 1] = '\0'
 *
 *     // Handle comments - remove everything after #
 *     SET comment_pos = find_char(line, '#')
 *     IF comment_pos is NOT NULL:
 *         // Only treat as comment if # is at start or preceded by space
 *         IF comment_pos == line OR *(comment_pos - 1) == ' ':
 *             SET *comment_pos = '\0'
 *
 *     RETURN line
 *
 * END FUNCTION
 *
 * Return: Pointer to input line, or NULL on EOF/error
 */

/**
 * handle_signal - Signal handler for SIGINT (Ctrl+C)
 * @sig: Signal number (unused but required by signal handler signature)
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION handle_signal(sig):
 *
 *     // Avoid unused parameter warning
 *     IGNORE sig parameter
 *
 *     // Print newline to move to new line
 *     PRINT "\n" to stdout
 *
 *     // Print new prompt
 *     PRINT "($) " to stdout
 *
 *     // Flush stdout to ensure prompt is displayed
 *     FLUSH stdout
 *
 *     // NOTE: Do NOT exit the shell
 *     // The shell should continue running after Ctrl+C
 *
 * END FUNCTION
 *
 * Return: Nothing (void)
 */

/**
 * read_input_noninteractive - Read input for non-interactive mode
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION read_input_noninteractive(info):
 *
 *     // Non-interactive mode: input comes from pipe or file
 *     // Read all input at once or line by line
 *
 *     DECLARE line as pointer to char
 *     DECLARE buffer_size as size_t = 0
 *
 *     // Read line by line
 *     SET chars_read = getline(&line, &buffer_size, stdin)
 *
 *     IF chars_read == -1:
 *         RETURN NULL
 *
 *     // Remove newline
 *     IF line ends with '\n':
 *         REMOVE trailing newline
 *
 *     RETURN line
 *
 * END FUNCTION
 */

/**
 * trim_whitespace - Remove leading and trailing whitespace
 * @str: String to trim
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION trim_whitespace(str):
 *
 *     IF str is NULL:
 *         RETURN NULL
 *
 *     // Find first non-whitespace character
 *     SET start = str
 *     WHILE *start is whitespace:
 *         INCREMENT start
 *
 *     // If entire string was whitespace
 *     IF *start == '\0':
 *         RETURN empty string
 *
 *     // Find last non-whitespace character
 *     SET end = str + strlen(str) - 1
 *     WHILE end > start AND *end is whitespace:
 *         DECREMENT end
 *
 *     // Create trimmed copy
 *     SET length = end - start + 1
 *     SET result = allocate(length + 1)
 *     COPY start to result for length bytes
 *     SET result[length] = '\0'
 *
 *     RETURN result
 *
 * END FUNCTION
 *
 * Return: Pointer to trimmed string (newly allocated)
 */

/**
 * is_empty_line - Check if a line is empty or only whitespace
 * @line: Line to check
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION is_empty_line(line):
 *
 *     IF line is NULL:
 *         RETURN TRUE
 *
 *     FOR each character in line:
 *         IF character is NOT whitespace:
 *             RETURN FALSE
 *
 *     RETURN TRUE
 *
 * END FUNCTION
 *
 * Return: 1 if empty/whitespace only, 0 otherwise
 */

