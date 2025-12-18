/*
=================================================================
PIPE – INTER PROCESS COMMUNICATION (IPC)
=================================================================

THIS PROGRAM DEMONSTRATES:
1. What a pipe is in Linux
2. How to create a pipe using pipe()
3. How parent and child processes communicate
4. How data flows through a pipe
5. How read and write ends of a pipe work

DEFINITION:
A pipe is an IPC mechanism that allows one process
to send data to another related process using
a unidirectional data channel.

SYNTAX:
int pipe(int fd[2]);

pid_t fork(void);

ssize_t read(int fd, void *buffer, size_t size);

ssize_t write(int fd, const void *buffer, size_t size);

SYNTAX EXPLANATION (WITH PARAMETERS):

pipe(int fd[2])
- fd[0] : Read end of the pipe
- fd[1] : Write end of the pipe
- Purpose: Creates a unidirectional communication channel

fork(void)
- Purpose: Creates a child process
- Return value:
  0   → child process
  >0  → parent process (child PID)

read(int fd, void *buffer, size_t size)
- fd      : File descriptor to read from (fd[0])
- buffer : Memory location to store read data
- size   : Maximum number of bytes to read
- Purpose: Reads data from the pipe

write(int fd, const void *buffer, size_t size)
- fd      : File descriptor to write to (fd[1])
- buffer : Data to be written into pipe
- size   : Number of bytes to write
- Purpose: Writes data into the pipe

KEY POINTS:
- Pipe is used between related processes (parent & child)
- Pipe is unidirectional (one-way)
- Data flows in FIFO order
- Pipe does not exist as a file
- Pipe blocks until reader and writer are ready

WHY PIPE?
- Simple parent-child communication
- Used internally by shell pipelines
- Fast and lightweight IPC

IMPORTANT APIs:
pipe()   -> Create pipe
fork()   -> Create child process
read()   -> Read data from pipe
write()  -> Write data into pipe
close()  -> Close pipe ends

WHAT THIS PROGRAM DOES (STEP BY STEP):

PARENT PROCESS FLOW:
STEP 1: Creates a pipe
STEP 2: Forks a child process
STEP 3: Writes data into the pipe
STEP 4: Closes write end

CHILD PROCESS FLOW:
STEP 1: Closes write end
STEP 2: Reads data from the pipe
STEP 3: Prints received data
STEP 4: Closes read end

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

1. Parent writes message into pipe
2. Child reads the message
3. Output will be:
   Child received message: Hello from Parent

=================================================================
*/

#include <stdio.h>     // For printf()
#include <unistd.h>    // For pipe(), fork(), read(), write(), close()
#include <string.h>    // For strlen()
#include <sys/types.h> // For pid_t

/*
-----------------------------------------------------------------
MAIN FUNCTION
-----------------------------------------------------------------
This is where the program starts execution.

We will see how parent and child communicate
using a pipe.
*/
int main()
{
    int fd[2];        // fd[0] = read end, fd[1] = write end
    pid_t pid;
    char buffer[100];

    /*
    STEP 1: Create pipe
    -------------------
    */
    pipe(fd);

    /*
    STEP 2: Create child process
    ----------------------------
    */
    pid = fork();

    /*
    CHILD PROCESS
    -------------
    */
    if (pid == 0)
    {
        /*
        STEP 3 (Child): Close write end
        --------------------------------
        */
        close(fd[1]);

        /*
        STEP 4 (Child): Read data
        -------------------------
        */
        read(fd[0], buffer, sizeof(buffer));
        printf("Child received message: %s\n", buffer);

        close(fd[0]);
    }

    /*
    PARENT PROCESS
    --------------
    */
    else
    {
        char message[] = "Hello from Parent";

        /*
        STEP 3 (Parent): Close read end
        --------------------------------
        */
        close(fd[0]);

        /*
        STEP 4 (Parent): Write data
        ----------------------------
        */
        write(fd[1], message, strlen(message) + 1);

        close(fd[1]);
    }

    return 0;
}

/*
=================================================================
SHORT NOTES – QUICK REVISION
=================================================================

1. Pipe is used for parent-child communication
2. Pipe is unidirectional
3. fd[0] is read end, fd[1] is write end
4. fork() creates related processes
5. Close unused ends to avoid deadlock
6. Data flows in FIFO order
7. Pipe exists only in memory
8. Used in shell pipelines

DEFINITION (IN SIMPLE WORDS):
A pipe is a mechanism that allows a parent
process to send data to its child process.

REAL-TIME EXAMPLES:
- ls | grep
- ps | wc
- Shell command pipelines

=================================================================
*/

