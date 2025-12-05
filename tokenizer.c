/*
 * PSEUDOCODE: tokenizer.c
 * ========================
 * Functions for tokenizing/parsing user input into arguments.
 * Splits strings into arrays of tokens based on delimiters.
 */

#include "shell.h"

/**
 * tokenize_input - Split input string into array of tokens
 * @input: Input string to tokenize
 * @delimiters: String of delimiter characters (e.g., " \t\n")
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION tokenize_input(input, delimiters):
 *
 *     IF input is NULL OR delimiters is NULL:
 *         RETURN NULL
 *
 *     // Step 1: Count tokens to allocate correct size
 *     SET token_count = count_tokens(input, delimiters)
 *
 *     IF token_count == 0:
 *         RETURN NULL
 *
 *     // Step 2: Allocate array for tokens (+1 for NULL terminator)
 *     SET tokens = allocate((token_count + 1) * sizeof(char *))
 *     IF tokens is NULL:
 *         RETURN NULL
 *
 *     // Step 3: Make a copy of input (strtok modifies the string)
 *     SET input_copy = duplicate_string(input)
 *     IF input_copy is NULL:
 *         FREE tokens
 *         RETURN NULL
 *
 *     // Step 4: Tokenize the string
 *     SET index = 0
 *     SET token = strtok(input_copy, delimiters)
 *
 *     WHILE token is NOT NULL:
 *         // Duplicate token and store in array
 *         SET tokens[index] = duplicate_string(token)
 *         
 *         IF tokens[index] is NULL:
 *             // Memory allocation failed, cleanup
 *             FOR i = 0 to index - 1:
 *                 FREE tokens[i]
 *             FREE tokens
 *             FREE input_copy
 *             RETURN NULL
 *
 *         INCREMENT index
 *         SET token = strtok(NULL, delimiters)
 *     END WHILE
 *
 *     // Step 5: NULL-terminate the array
 *     SET tokens[index] = NULL
 *
 *     // Step 6: Free the input copy
 *     FREE input_copy
 *
 *     RETURN tokens
 *
 * END FUNCTION
 *
 * Return: Array of token strings, NULL-terminated, or NULL on failure
 */

/**
 * count_tokens - Count the number of tokens in a string
 * @input: Input string
 * @delimiters: Delimiter characters
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION count_tokens(input, delimiters):
 *
 *     IF input is NULL:
 *         RETURN 0
 *
 *     SET count = 0
 *     SET in_token = FALSE
 *
 *     FOR each character in input:
 *         
 *         // Check if character is a delimiter
 *         SET is_delimiter = FALSE
 *         FOR each delimiter in delimiters:
 *             IF character == delimiter:
 *                 SET is_delimiter = TRUE
 *                 BREAK
 *
 *         IF is_delimiter:
 *             // End of a token
 *             SET in_token = FALSE
 *         ELSE:
 *             // Non-delimiter character
 *             IF in_token is FALSE:
 *                 // Start of new token
 *                 INCREMENT count
 *                 SET in_token = TRUE
 *
 *     END FOR
 *
 *     RETURN count
 *
 * END FUNCTION
 *
 * Return: Number of tokens in the string
 */

/**
 * tokenize_to_list - Alternative: tokenize into a linked list
 * @input: Input string to tokenize
 * @delimiters: Delimiter characters
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION tokenize_to_list(input, delimiters):
 *
 *     // Alternative implementation using linked list
 *     // Useful when number of tokens is unknown
 *
 *     SET head = NULL
 *     SET tail = NULL
 *
 *     SET input_copy = duplicate_string(input)
 *     SET token = strtok(input_copy, delimiters)
 *
 *     WHILE token is NOT NULL:
 *         SET new_node = allocate(sizeof(token_node))
 *         SET new_node.value = duplicate_string(token)
 *         SET new_node.next = NULL
 *
 *         IF head is NULL:
 *             SET head = new_node
 *             SET tail = new_node
 *         ELSE:
 *             SET tail.next = new_node
 *             SET tail = new_node
 *
 *         SET token = strtok(NULL, delimiters)
 *     END WHILE
 *
 *     FREE input_copy
 *     RETURN head
 *
 * END FUNCTION
 *
 * Return: Head of linked list of tokens
 */

/**
 * handle_quotes - Handle quoted strings (bonus feature)
 * @input: Input string that may contain quotes
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION handle_quotes(input):
 *
 *     // Handle single and double quotes
 *     // Text inside quotes should be treated as a single token
 *
 *     SET tokens = empty list
 *     SET current_token = empty string
 *     SET in_single_quote = FALSE
 *     SET in_double_quote = FALSE
 *
 *     FOR each character in input:
 *
 *         IF character == '\'' AND NOT in_double_quote:
 *             TOGGLE in_single_quote
 *             CONTINUE
 *
 *         IF character == '"' AND NOT in_single_quote:
 *             TOGGLE in_double_quote
 *             CONTINUE
 *
 *         IF is_whitespace(character) AND NOT in_single_quote AND NOT in_double_quote:
 *             // End of token
 *             IF current_token is NOT empty:
 *                 ADD current_token to tokens
 *                 SET current_token = empty string
 *             CONTINUE
 *
 *         // Regular character or quoted whitespace
 *         APPEND character to current_token
 *
 *     END FOR
 *
 *     // Add last token if any
 *     IF current_token is NOT empty:
 *         ADD current_token to tokens
 *
 *     RETURN tokens
 *
 * END FUNCTION
 *
 * Return: Array of tokens with quotes properly handled
 */

/**
 * is_delimiter - Check if a character is a delimiter
 * @c: Character to check
 * @delimiters: String of delimiter characters
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION is_delimiter(c, delimiters):
 *
 *     FOR each delimiter in delimiters:
 *         IF c == delimiter:
 *             RETURN TRUE
 *
 *     RETURN FALSE
 *
 * END FUNCTION
 *
 * Return: 1 if character is a delimiter, 0 otherwise
 */

