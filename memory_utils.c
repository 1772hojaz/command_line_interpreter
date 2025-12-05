/*
 * PSEUDOCODE: memory_utils.c
 * ===========================
 * Memory management utility functions.
 * Handles allocation, reallocation, and freeing.
 */

#include "shell.h"

/**
 * _realloc - Reallocate a memory block
 * @ptr: Pointer to previous block
 * @old_size: Size of previous block
 * @new_size: Size of new block
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _realloc(ptr, old_size, new_size):
 *
 *     // If new_size is 0, free and return NULL
 *     IF new_size == 0:
 *         FREE ptr
 *         RETURN NULL
 *
 *     // If ptr is NULL, just allocate
 *     IF ptr is NULL:
 *         RETURN allocate(new_size)
 *
 *     // If same size, return original
 *     IF new_size == old_size:
 *         RETURN ptr
 *
 *     // Allocate new block
 *     SET new_ptr = allocate(new_size)
 *     IF new_ptr is NULL:
 *         RETURN NULL
 *
 *     // Copy old data
 *     SET copy_size = minimum(old_size, new_size)
 *     FOR i = 0 to copy_size - 1:
 *         SET new_ptr[i] = ptr[i]
 *
 *     // Free old block
 *     FREE ptr
 *
 *     RETURN new_ptr
 *
 * END FUNCTION
 *
 * Return: Pointer to new block, or NULL on failure
 */

/**
 * free_string_array - Free array of strings
 * @arr: Array to free
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION free_string_array(arr):
 *
 *     IF arr is NULL:
 *         RETURN
 *
 *     SET index = 0
 *
 *     // Free each string
 *     WHILE arr[index] is NOT NULL:
 *         FREE arr[index]
 *         INCREMENT index
 *
 *     // Free the array itself
 *     FREE arr
 *
 * END FUNCTION
 */

/**
 * free_shell_info - Free all resources in shell info
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION free_shell_info(info):
 *
 *     IF info is NULL:
 *         RETURN
 *
 *     // Free input buffer
 *     IF info.input is NOT NULL:
 *         FREE info.input
 *         SET info.input = NULL
 *
 *     // Free arguments array
 *     IF info.args is NOT NULL:
 *         CALL free_string_array(info.args)
 *         SET info.args = NULL
 *
 *     // Free command path
 *     IF info.cmd_path is NOT NULL:
 *         FREE info.cmd_path
 *         SET info.cmd_path = NULL
 *
 *     // Free environment copy
 *     IF info.env is NOT NULL:
 *         CALL free_string_array(info.env)
 *         SET info.env = NULL
 *
 *     // Free history if implemented
 *     IF info.history is NOT NULL:
 *         CALL free_history(info.history)
 *         SET info.history = NULL
 *
 *     // Free aliases if implemented
 *     IF info.aliases is NOT NULL:
 *         CALL free_aliases(info.aliases)
 *         SET info.aliases = NULL
 *
 * END FUNCTION
 */

/**
 * _memset - Fill memory with a constant byte
 * @s: Pointer to memory area
 * @b: Byte to fill with
 * @n: Number of bytes to fill
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _memset(s, b, n):
 *
 *     IF s is NULL:
 *         RETURN NULL
 *
 *     SET ptr = s
 *
 *     FOR i = 0 to n - 1:
 *         SET ptr[i] = b
 *
 *     RETURN s
 *
 * END FUNCTION
 *
 * Return: Pointer to memory area
 */

/**
 * _memcpy - Copy memory area
 * @dest: Destination
 * @src: Source
 * @n: Number of bytes
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _memcpy(dest, src, n):
 *
 *     IF dest is NULL OR src is NULL:
 *         RETURN NULL
 *
 *     FOR i = 0 to n - 1:
 *         SET dest[i] = src[i]
 *
 *     RETURN dest
 *
 * END FUNCTION
 *
 * Return: Pointer to destination
 */

/**
 * _calloc - Allocate and zero-initialize memory
 * @nmemb: Number of elements
 * @size: Size of each element
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION _calloc(nmemb, size):
 *
 *     IF nmemb == 0 OR size == 0:
 *         RETURN NULL
 *
 *     SET total_size = nmemb * size
 *     SET ptr = allocate(total_size)
 *
 *     IF ptr is NULL:
 *         RETURN NULL
 *
 *     // Zero-initialize
 *     _memset(ptr, 0, total_size)
 *
 *     RETURN ptr
 *
 * END FUNCTION
 *
 * Return: Pointer to allocated memory, or NULL
 */

