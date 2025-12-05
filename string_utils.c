/*
 * PSEUDOCODE: string_utils.c
 * ===========================
 * String manipulation utility functions.
 * Custom implementations of common string functions.
 */

#include "shell.h"

/**
 * _strlen - Calculate the length of a string
 * @str: String to measure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _strlen(str):
 *
 *     IF str is NULL:
 *         RETURN 0
 *
 *     SET length = 0
 *
 *     WHILE str[length] is NOT '\0':
 *         INCREMENT length
 *
 *     RETURN length
 *
 * END FUNCTION
 *
 * Return: Length of the string
 */

/**
 * _strcmp - Compare two strings
 * @s1: First string
 * @s2: Second string
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _strcmp(s1, s2):
 *
 *     SET index = 0
 *
 *     // Compare characters until we find a difference or end
 *     WHILE s1[index] is NOT '\0' AND s2[index] is NOT '\0':
 *         IF s1[index] != s2[index]:
 *             RETURN s1[index] - s2[index]
 *         INCREMENT index
 *
 *     // Return difference of final characters
 *     // (handles different length strings)
 *     RETURN s1[index] - s2[index]
 *
 * END FUNCTION
 *
 * Return: 0 if equal, negative if s1 < s2, positive if s1 > s2
 */

/**
 * _strncmp - Compare first n characters of two strings
 * @s1: First string
 * @s2: Second string
 * @n: Maximum number of characters to compare
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _strncmp(s1, s2, n):
 *
 *     IF n == 0:
 *         RETURN 0
 *
 *     SET index = 0
 *
 *     WHILE index < n:
 *         IF s1[index] != s2[index]:
 *             RETURN s1[index] - s2[index]
 *
 *         IF s1[index] == '\0':
 *             BREAK  // End of string reached
 *
 *         INCREMENT index
 *
 *     RETURN 0
 *
 * END FUNCTION
 *
 * Return: 0 if equal up to n chars, difference otherwise
 */

/**
 * _strcpy - Copy a string
 * @dest: Destination buffer
 * @src: Source string
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _strcpy(dest, src):
 *
 *     IF dest is NULL OR src is NULL:
 *         RETURN NULL
 *
 *     SET index = 0
 *
 *     // Copy each character including null terminator
 *     WHILE src[index] is NOT '\0':
 *         SET dest[index] = src[index]
 *         INCREMENT index
 *
 *     SET dest[index] = '\0'
 *
 *     RETURN dest
 *
 * END FUNCTION
 *
 * Return: Pointer to destination
 */

/**
 * _strdup - Duplicate a string (allocate and copy)
 * @str: String to duplicate
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _strdup(str):
 *
 *     IF str is NULL:
 *         RETURN NULL
 *
 *     // Calculate length
 *     SET length = _strlen(str)
 *
 *     // Allocate memory (+1 for null terminator)
 *     SET copy = allocate(length + 1)
 *
 *     IF copy is NULL:
 *         RETURN NULL
 *
 *     // Copy the string
 *     _strcpy(copy, str)
 *
 *     RETURN copy
 *
 * END FUNCTION
 *
 * Return: Pointer to new string, or NULL on failure
 */

/**
 * _strcat - Concatenate two strings
 * @dest: Destination string (must have enough space)
 * @src: Source string to append
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _strcat(dest, src):
 *
 *     IF dest is NULL OR src is NULL:
 *         RETURN NULL
 *
 *     // Find end of dest
 *     SET dest_len = _strlen(dest)
 *     SET src_index = 0
 *
 *     // Append src to dest
 *     WHILE src[src_index] is NOT '\0':
 *         SET dest[dest_len + src_index] = src[src_index]
 *         INCREMENT src_index
 *
 *     SET dest[dest_len + src_index] = '\0'
 *
 *     RETURN dest
 *
 * END FUNCTION
 *
 * Return: Pointer to destination
 */

/**
 * _strchr - Locate first occurrence of character in string
 * @str: String to search
 * @c: Character to find
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _strchr(str, c):
 *
 *     IF str is NULL:
 *         RETURN NULL
 *
 *     SET index = 0
 *
 *     WHILE str[index] is NOT '\0':
 *         IF str[index] == c:
 *             RETURN pointer to str[index]
 *         INCREMENT index
 *
 *     // Check if looking for null terminator
 *     IF c == '\0':
 *         RETURN pointer to str[index]
 *
 *     RETURN NULL
 *
 * END FUNCTION
 *
 * Return: Pointer to character, or NULL if not found
 */

/**
 * _strstr - Find substring in string
 * @haystack: String to search in
 * @needle: Substring to find
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _strstr(haystack, needle):
 *
 *     IF haystack is NULL OR needle is NULL:
 *         RETURN NULL
 *
 *     IF needle is empty:
 *         RETURN haystack
 *
 *     SET needle_len = _strlen(needle)
 *     SET h_index = 0
 *
 *     WHILE haystack[h_index] is NOT '\0':
 *
 *         // Check if needle matches starting at this position
 *         SET match = TRUE
 *         FOR n_index = 0 to needle_len - 1:
 *             IF haystack[h_index + n_index] != needle[n_index]:
 *                 SET match = FALSE
 *                 BREAK
 *             IF haystack[h_index + n_index] == '\0':
 *                 RETURN NULL  // haystack ended before full match
 *
 *         IF match:
 *             RETURN pointer to haystack[h_index]
 *
 *         INCREMENT h_index
 *
 *     RETURN NULL
 *
 * END FUNCTION
 *
 * Return: Pointer to beginning of substring, or NULL if not found
 */

/**
 * starts_with - Check if string starts with prefix
 * @haystack: String to check
 * @needle: Prefix to look for
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION starts_with(haystack, needle):
 *
 *     IF haystack is NULL OR needle is NULL:
 *         RETURN NULL
 *
 *     SET index = 0
 *
 *     WHILE needle[index] is NOT '\0':
 *         IF haystack[index] != needle[index]:
 *             RETURN NULL
 *         INCREMENT index
 *
 *     // Return pointer to rest of haystack after the prefix
 *     RETURN pointer to haystack[index]
 *
 * END FUNCTION
 *
 * Return: Pointer to rest of string, or NULL if no match
 */

/**
 * _atoi - Convert string to integer
 * @str: String to convert
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _atoi(str):
 *
 *     IF str is NULL:
 *         RETURN 0
 *
 *     SET result = 0
 *     SET sign = 1
 *     SET index = 0
 *
 *     // Skip whitespace
 *     WHILE str[index] is whitespace:
 *         INCREMENT index
 *
 *     // Handle optional sign
 *     IF str[index] == '-':
 *         SET sign = -1
 *         INCREMENT index
 *     ELSE IF str[index] == '+':
 *         INCREMENT index
 *
 *     // Convert digits
 *     WHILE str[index] is a digit ('0'-'9'):
 *         SET result = result * 10 + (str[index] - '0')
 *         INCREMENT index
 *
 *     RETURN result * sign
 *
 * END FUNCTION
 *
 * Return: Converted integer value
 */

/**
 * _itoa - Convert integer to string
 * @num: Number to convert
 * @buffer: Buffer to store result
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _itoa(num, buffer):
 *
 *     IF buffer is NULL:
 *         RETURN NULL
 *
 *     // Handle 0 specially
 *     IF num == 0:
 *         SET buffer[0] = '0'
 *         SET buffer[1] = '\0'
 *         RETURN buffer
 *
 *     SET index = 0
 *     SET is_negative = FALSE
 *
 *     // Handle negative numbers
 *     IF num < 0:
 *         SET is_negative = TRUE
 *         SET num = -num
 *
 *     // Extract digits (in reverse order)
 *     SET temp_buffer[20]
 *     WHILE num > 0:
 *         SET temp_buffer[index] = (num % 10) + '0'
 *         SET num = num / 10
 *         INCREMENT index
 *
 *     // Add minus sign if needed
 *     IF is_negative:
 *         SET temp_buffer[index] = '-'
 *         INCREMENT index
 *
 *     // Reverse into buffer
 *     FOR i = 0 to index - 1:
 *         SET buffer[i] = temp_buffer[index - 1 - i]
 *
 *     SET buffer[index] = '\0'
 *
 *     RETURN buffer
 *
 * END FUNCTION
 *
 * Return: Pointer to buffer
 */

