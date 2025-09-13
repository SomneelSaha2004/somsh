# somsh - A Simple Unix Shell

`somsh` is a custom command-line interpreter for Unix-like systems, written in C. This project was developed as part of the CS2106 Introduction to Operating Systems module and serves as a practical demonstration of fundamental OS concepts related to process management, inter-process communication, and I/O redirection.

## Features

* **Command Execution**: Executes programs in both the foreground and background (`&`).
* **Command Chaining**: Supports sequential execution of multiple commands using the semicolon (`;`) separator.
* **I/O Redirection**: Redirects standard input (`<`), standard output (`>`), and standard error (`2>`) to and from files.
* **Process Management**:
    * Tracks the status of all launched processes (`info` command).
    * Allows explicit waiting for background processes (`wait` command).
    * Enables graceful termination of running processes (`terminate` command).

---

## Key Concepts Learned

This project provided hands-on experience with several core operating systems principles:

### 1. Process Creation and Management

* **The `fork-exec` Model**: The cornerstone of running new programs in Unix. The `fork()` system call is used to create a child process that is a near-identical clone of the parent shell. The child process then uses an `exec`-family function (like `execvp()`) to replace its own memory space with the new program to be executed.

* **Process IDs (PIDs)**: Understood the role of PIDs as unique identifiers for processes, which are essential for tracking, waiting, and sending signals to specific jobs.

* **Foreground and Background Execution**: Implemented the distinction between a foreground process, where the parent shell must block and wait using `waitpid()`, and a background process, where the parent shell continues to accept new commands immediately after the child is created.

### 2. Process Control and Signals

* **Waiting on Processes**: Mastered the `waitpid()` system call to manage child processes. This included:
    * **Blocking Waits**: For foreground commands, the shell waits until the specific child process terminates.
    * **Non-Blocking Waits**: Implemented a "reaper" loop using the `WNOHANG` option to periodically clean up any background processes that have terminated, ensuring no "zombie" processes are left behind.

* **Signals**: Learned about signals as a fundamental mechanism for asynchronous inter-process communication. Specifically, used the `kill()` system call to send `SIGTERM`, a signal that politely requests a process to terminate gracefully.

* **Exit Statuses**: Gained experience in interpreting the status codes returned by `waitpid()`. Used macros like `WIFEXITED()` and `WEXITSTATUS()` to determine if a child exited normally and to get its return code, and `WIFSIGNALED()` and `WTERMSIG()` to identify if a child was terminated by a signal.

### 3. I/O Redirection and File Descriptors

* **File Descriptors**: Worked directly with the Unix concept of file descriptors, understanding the standard streams: `0` (stdin), `1` (stdout), and `2` (stderr).

* **System Calls for I/O**: Used the `open()` system call with various flags (`O_RDONLY`, `O_WRONLY`, `O_CREAT`, `O_TRUNC`) to get file descriptors for disk files.

* **The `dup2()` System Call**: Implemented `dup2()` as the core mechanism for I/O redirection. This powerful system call allows a process to "re-wire" its standard file descriptors to point to different files. This logic was performed in the child process before the `execvp()` call, so the new program would inherit the redirected streams transparently.

---

## How to Build and Run

1.  **Build the shell:**
    ```bash
    make
    ```
2.  **Run the shell with the fork monitor:**
    ```bash
    ./monitor somsh
    ```

## Supported Commands

| Command | Description |
| :--- | :--- |
| `{program} {args...}` | Runs a program in the foreground. |
| `{program} {args...} &` | Runs a program in the background. |
| `{cmd1} ; {cmd2}` | Runs multiple commands sequentially. |
| `... < in > out 2> err` | Redirects stdin, stdout, and stderr. |
| `info {0\|1\|2\|3}` | Displays process status information. |
| `wait {PID}` | Waits for a specific background process to finish. |
| `terminate {PID}` | Sends a termination signal to a running process. |
| `quit` | Exits the shell, terminating all running child processes. |