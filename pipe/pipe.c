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
A pipe is an IPC mechanism that allows one process to send data
to another process using a unidirectional data channel.

KEY POINTS:
- Pipe is used between related processes (parent & child)
- Pipe is unidirectional (one-way)
- Data written at one end is read from the other end
- Pipe works like a FIFO (First In First Out)

PIPE ENDS:
fd[0] -> Read end
fd[1] -> Write end

WHY PIPE?
- Simple communication between parent and child
- Used in shells (ls | grep)
- Fast and lightweight IPC

IMPORTANT APIs:
pipe()   -> Create a pipe
fork()   -> Create child process
read()   -> Read data from pipe
write()  -> Write data to pipe
close()  -> Close unused pipe ends

WHAT THIS PROGRAM DOES (STEP BY STEP):

PARENT PROCESS FLOW:
STEP 1: Creates a pipe
STEP 2: Forks a child process
STEP 3: Writes data into the pipe
STEP 4: Closes write end

CHILD PROCESS FLOW:
STEP 1: Reads data from the pipe
STEP 2: Prints received data
STEP 3: Closes read end

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

1. Parent writes a message into the pipe
2. Child reads the message from the pipe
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
    int fd[2];   // fd[0] = read end, fd[1] = write end
    pid_t pid;
    char buffer[100];

    /*
    STEP 1: Create the pipe
    -----------------------
    pipe(fd) creates a communication channel.

    fd[0] -> used for reading
    fd[1] -> used for writing
    */
    if (pipe(fd) == -1)
    {
        printf("Pipe creation failed\n");
        return 1;
    }

    /*
    STEP 2: Create child process
    ----------------------------
    fork() creates a new process.
    Parent and child will share the pipe.
    */
    pid = fork();

    /*
    CHILD PROCESS
    -------------
    fork() returns 0 in child
    */
    if (pid == 0)
    {
        /*
        STEP 3 (Child): Close write end
        --------------------------------
        Child only reads, so write end is closed.
        */
        close(fd[1]);

        /*
        STEP 4 (Child): Read from pipe
        ------------------------------
        Child reads data written by parent.
        */
        read(fd[0], buffer, sizeof(buffer));

        printf("Child received message: %s\n", buffer);

        /*
        STEP 5 (Child): Close read end
        */
        close(fd[0]);
    }

    /*
    PARENT PROCESS
    --------------
    fork() returns child PID in parent
    */
    else
    {
        char message[] = "Hello from Parent";

        /*
        STEP 3 (Parent): Close read end
        --------------------------------
        Parent only writes, so read end is closed.
        */
        close(fd[0]);

        /*
        STEP 4 (Parent): Write to pipe
        ------------------------------
        Data written here is read by child.
        */
        write(fd[1], message, strlen(message) + 1);

        /*
        STEP 5 (Parent): Close write end
        */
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
3. pipe() creates two file descriptors
4. fd[0] is read end, fd[1] is write end
5. fork() is required to create related processes
6. Close unused ends to avoid deadlock
7. Data flows in FIFO order
8. Used internally by shell commands

DEFINITION (IN SIMPLE WORDS):
A pipe is a way for one process to send data
directly to another related process.

REAL-TIME EXAMPLES:
- ls | wc
- ps | grep
- Parent sending data to child process

=================================================================
*/

