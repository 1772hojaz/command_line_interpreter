/*
 * PSEUDOCODE: executor.c
 * =======================
 * Functions for executing commands using fork and execve.
 * Handles process creation and waiting.
 */

#include "shell.h"

/**
 * execute_command - Execute a command in a child process
 * @info: Pointer to shell info structure
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION execute_command(info):
 *
 *     DECLARE pid as pid_t
 *     DECLARE status as integer
 *     DECLARE wait_result as pid_t
 *
 *     // Step 1: Fork to create child process
 *     SET pid = fork()
 *
 *     // Step 2: Handle fork result
 *     IF pid == -1:
 *         // Fork failed
 *         PRINT error message using perror("fork")
 *         RETURN 1
 *
 *     IF pid == 0:
 *         // ========== CHILD PROCESS ==========
 *
 *         // Execute the command using execve
 *         // execve(path, arguments, environment)
 *         SET result = execve(info.cmd_path, info.args, info.env)
 *
 *         // If execve returns, it means it failed
 *         // (successful execve never returns)
 *         IF result == -1:
 *             // Print error based on errno
 *             IF errno == ENOENT:
 *                 PRINT "Command not found"
 *                 exit(127)
 *             ELSE IF errno == EACCES:
 *                 PRINT "Permission denied"
 *                 exit(126)
 *             ELSE:
 *                 PRINT error using perror
 *                 exit(1)
 *
 *     ELSE:
 *         // ========== PARENT PROCESS ==========
 *
 *         // Wait for child to complete
 *         LOOP:
 *             SET wait_result = waitpid(pid, &status, WUNTRACED)
 *
 *             // Check if child was stopped (not terminated)
 *             IF WIFEXITED(status):
 *                 // Child exited normally
 *                 RETURN WEXITSTATUS(status)
 *
 *             IF WIFSIGNALED(status):
 *                 // Child was killed by a signal
 *                 RETURN 128 + WTERMSIG(status)
 *
 *             IF WIFSTOPPED(status) is FALSE:
 *                 BREAK from loop
 *         END LOOP
 *
 *     RETURN status
 *
 * END FUNCTION
 *
 * Return: Exit status of the command
 */

/**
 * fork_and_execute - Create child process and execute command
 * @cmd_path: Full path to the command
 * @args: Array of arguments (args[0] is command name)
 * @env: Environment variables array
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION fork_and_execute(cmd_path, args, env):
 *
 *     SET pid = fork()
 *
 *     IF pid == -1:
 *         RETURN -1  // Fork failed
 *
 *     IF pid == 0:
 *         // Child process
 *         execve(cmd_path, args, env)
 *         
 *         // If we get here, execve failed
 *         exit(EXIT_FAILURE)
 *
 *     ELSE:
 *         // Parent process
 *         SET status = 0
 *         waitpid(pid, &status, 0)
 *
 *         IF WIFEXITED(status):
 *             RETURN WEXITSTATUS(status)
 *         
 *         RETURN -1
 *
 * END FUNCTION
 *
 * Return: Exit status of child, or -1 on error
 */

/**
 * execute_pipe - Handle pipe commands (bonus feature)
 * @info: Pointer to shell info structure
 * @cmd1: First command (output goes to pipe)
 * @cmd2: Second command (input comes from pipe)
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION execute_pipe(info, cmd1, cmd2):
 *
 *     DECLARE pipe_fd[2] as integer array  // [0]=read, [1]=write
 *
 *     // Step 1: Create pipe
 *     IF pipe(pipe_fd) == -1:
 *         PRINT error
 *         RETURN -1
 *
 *     // Step 2: Fork first child (for cmd1)
 *     SET pid1 = fork()
 *
 *     IF pid1 == 0:
 *         // First child: execute cmd1, output to pipe
 *         close(pipe_fd[0])  // Close read end
 *         dup2(pipe_fd[1], STDOUT_FILENO)  // Redirect stdout to pipe
 *         close(pipe_fd[1])
 *
 *         // Execute cmd1
 *         execve(cmd1_path, cmd1_args, env)
 *         exit(1)
 *
 *     // Step 3: Fork second child (for cmd2)
 *     SET pid2 = fork()
 *
 *     IF pid2 == 0:
 *         // Second child: execute cmd2, input from pipe
 *         close(pipe_fd[1])  // Close write end
 *         dup2(pipe_fd[0], STDIN_FILENO)  // Redirect stdin from pipe
 *         close(pipe_fd[0])
 *
 *         // Execute cmd2
 *         execve(cmd2_path, cmd2_args, env)
 *         exit(1)
 *
 *     // Step 4: Parent closes both ends and waits
 *     close(pipe_fd[0])
 *     close(pipe_fd[1])
 *     waitpid(pid1, &status1, 0)
 *     waitpid(pid2, &status2, 0)
 *
 *     RETURN status2  // Return status of last command
 *
 * END FUNCTION
 *
 * Return: Exit status of the last command in pipe
 */

/**
 * execute_redirect_out - Handle output redirection (>)
 * @info: Pointer to shell info structure
 * @filename: File to redirect output to
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION execute_redirect_out(info, filename):
 *
 *     SET pid = fork()
 *
 *     IF pid == 0:
 *         // Child process
 *
 *         // Open file for writing (create if not exists, truncate if exists)
 *         SET fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644)
 *         IF fd == -1:
 *             PRINT error
 *             exit(1)
 *
 *         // Redirect stdout to file
 *         dup2(fd, STDOUT_FILENO)
 *         close(fd)
 *
 *         // Execute command
 *         execve(info.cmd_path, info.args, info.env)
 *         exit(1)
 *
 *     ELSE:
 *         // Parent: wait for child
 *         waitpid(pid, &status, 0)
 *         RETURN WEXITSTATUS(status)
 *
 * END FUNCTION
 *
 * Return: Exit status
 */

/**
 * execute_redirect_in - Handle input redirection (<)
 * @info: Pointer to shell info structure
 * @filename: File to read input from
 *
 * PSEUDOCODE:
 * -----------
 * FUNCTION execute_redirect_in(info, filename):
 *
 *     SET pid = fork()
 *
 *     IF pid == 0:
 *         // Child process
 *
 *         // Open file for reading
 *         SET fd = open(filename, O_RDONLY)
 *         IF fd == -1:
 *             PRINT "No such file or directory"
 *             exit(1)
 *
 *         // Redirect stdin from file
 *         dup2(fd, STDIN_FILENO)
 *         close(fd)
 *
 *         // Execute command
 *         execve(info.cmd_path, info.args, info.env)
 *         exit(1)
 *
 *     ELSE:
 *         // Parent: wait for child
 *         waitpid(pid, &status, 0)
 *         RETURN WEXITSTATUS(status)
 *
 * END FUNCTION
 *
 * Return: Exit status
 */

