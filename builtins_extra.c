/*
 * PSEUDOCODE: builtins_extra.c
 * =============================
 * Additional built-in commands: cd, setenv, unsetenv
 * These require more complex logic than basic builtins.
 */

#include "shell.h"

/**
 * builtin_cd - Change the current directory
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION builtin_cd(info):
 *
 *     DECLARE target_dir as pointer to char
 *     DECLARE current_dir[1024] as char buffer
 *
 *     // Get current directory before changing
 *     getcwd(current_dir, sizeof(current_dir))
 *
 *     // Determine target directory
 *     IF info.args[1] is NULL:
 *         // No argument: go to HOME
 *         SET target_dir = get_env_value(info, "HOME")
 *         IF target_dir is NULL:
 *             PRINT "cd: HOME not set"
 *             RETURN 1
 *
 *     ELSE IF string_compare(info.args[1], "-") == 0:
 *         // Argument is "-": go to OLDPWD
 *         SET target_dir = get_env_value(info, "OLDPWD")
 *         IF target_dir is NULL:
 *             PRINT "cd: OLDPWD not set"
 *             RETURN 1
 *         // Print the directory we're changing to
 *         PRINT target_dir + newline
 *
 *     ELSE:
 *         // Use the provided directory
 *         SET target_dir = info.args[1]
 *
 *     // Attempt to change directory
 *     IF chdir(target_dir) == -1:
 *         // Change failed
 *         PRINT "cd: can't cd to " + target_dir
 *         RETURN 1
 *
 *     // Update environment variables
 *     // Set OLDPWD to previous directory
 *     CALL set_env_value(info, "OLDPWD", current_dir)
 *
 *     // Set PWD to new directory
 *     getcwd(current_dir, sizeof(current_dir))
 *     CALL set_env_value(info, "PWD", current_dir)
 *
 *     RETURN 0  // Success
 *
 * END FUNCTION
 *
 * Return: 0 on success, 1 on failure
 */

/**
 * builtin_setenv - Set an environment variable
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION builtin_setenv(info):
 *
 *     // Check for correct number of arguments
 *     // Usage: setenv VARIABLE VALUE
 *     IF info.args[1] is NULL OR info.args[2] is NULL:
 *         PRINT "Usage: setenv VARIABLE VALUE"
 *         RETURN 1
 *
 *     // Validate variable name
 *     // Variable name should not contain '='
 *     IF info.args[1] contains '=':
 *         PRINT "setenv: invalid variable name"
 *         RETURN 1
 *
 *     // Variable name should start with letter or underscore
 *     IF NOT is_valid_env_name(info.args[1]):
 *         PRINT "setenv: invalid variable name"
 *         RETURN 1
 *
 *     // Set the environment variable
 *     SET result = set_env_value(info, info.args[1], info.args[2])
 *
 *     IF result == -1:
 *         PRINT "setenv: failed to set variable"
 *         RETURN 1
 *
 *     RETURN 0  // Success
 *
 * END FUNCTION
 *
 * Return: 0 on success, 1 on failure
 */

/**
 * builtin_unsetenv - Remove an environment variable
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION builtin_unsetenv(info):
 *
 *     // Check for correct number of arguments
 *     // Usage: unsetenv VARIABLE
 *     IF info.args[1] is NULL:
 *         PRINT "Usage: unsetenv VARIABLE"
 *         RETURN 1
 *
 *     // Remove the environment variable
 *     SET result = unset_env_value(info, info.args[1])
 *
 *     // Note: unsetting a non-existent variable is not an error
 *
 *     RETURN 0  // Always succeeds
 *
 * END FUNCTION
 *
 * Return: 0 (always succeeds)
 */

/**
 * builtin_alias - Handle command aliases (bonus)
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION builtin_alias(info):
 *
 *     // If no arguments, print all aliases
 *     IF info.args[1] is NULL:
 *         FOR each alias in info.aliases:
 *             PRINT alias.name + "='" + alias.value + "'"
 *         RETURN 0
 *
 *     // Process each argument
 *     FOR index = 1 to end of info.args:
 *         SET arg = info.args[index]
 *
 *         // Check if argument contains '='
 *         SET equals_pos = find_char(arg, '=')
 *
 *         IF equals_pos is NOT NULL:
 *             // Setting an alias: name=value
 *             SET name = substring(arg, 0, equals_pos - arg)
 *             SET value = equals_pos + 1
 *
 *             // Remove surrounding quotes from value if present
 *             SET value = strip_quotes(value)
 *
 *             // Add or update alias
 *             CALL add_alias(info, name, value)
 *
 *         ELSE:
 *             // Printing an alias
 *             SET alias = find_alias(info, arg)
 *
 *             IF alias is NOT NULL:
 *                 PRINT arg + "='" + alias.value + "'"
 *             ELSE:
 *                 PRINT "alias: " + arg + " not found"
 *                 SET status = 1
 *
 *     RETURN status
 *
 * END FUNCTION
 *
 * Return: 0 on success, 1 if any alias not found
 */

/**
 * is_valid_env_name - Validate environment variable name
 * @name: Variable name to validate
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION is_valid_env_name(name):
 *
 *     IF name is NULL OR name is empty:
 *         RETURN FALSE
 *
 *     // First character must be letter or underscore
 *     IF name[0] is NOT letter AND name[0] is NOT '_':
 *         RETURN FALSE
 *
 *     // Remaining characters must be alphanumeric or underscore
 *     FOR index = 1 to length of name:
 *         IF name[index] is NOT alphanumeric AND name[index] is NOT '_':
 *             RETURN FALSE
 *
 *     RETURN TRUE
 *
 * END FUNCTION
 *
 * Return: 1 if valid, 0 otherwise
 */

/**
 * builtin_history - Display command history (bonus)
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION builtin_history(info):
 *
 *     SET index = 1
 *
 *     FOR each entry in info.history:
 *         // Print with line number
 *         PRINT formatted(index, entry.command)
 *         INCREMENT index
 *
 *     RETURN 0
 *
 * END FUNCTION
 *
 * Return: 0 (always succeeds)
 */

/**
 * add_to_history - Add command to history list
 * @info: Pointer to shell info structure
 * @command: Command string to add
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION add_to_history(info, command):
 *
 *     // Skip empty commands
 *     IF command is NULL OR command is empty:
 *         RETURN
 *
 *     // Skip if same as last command
 *     IF info.history is NOT empty:
 *         IF last entry equals command:
 *             RETURN
 *
 *     // Add to history
 *     SET new_entry = duplicate_string(command)
 *     APPEND new_entry to info.history
 *
 *     // Limit history size (e.g., 4096 entries)
 *     IF history count > MAX_HISTORY:
 *         REMOVE oldest entry
 *
 * END FUNCTION
 */

