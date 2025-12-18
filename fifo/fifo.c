/*
=================================================================
FIFO (NAMED PIPE) – INTER PROCESS COMMUNICATION (IPC)
=================================================================

THIS PROGRAM DEMONSTRATES:
1. What a FIFO (Named Pipe) is in Linux
2. How to create a FIFO using mkfifo()
3. How unrelated processes can communicate
4. How data is written and read using FIFO
5. How FIFO persists as a file in filesystem

DEFINITION:
A FIFO (First In First Out), also called a Named Pipe,
is an IPC mechanism that allows unrelated processes
to communicate using a special file.

SYNTAX:
mkfifo(const char *pathname, mode_t mode);

open(const char *pathname, int flags);

read(int fd, void *buffer, size_t size);

write(int fd, const void *buffer, size_t size);

SYNTAX EXPLANATION (WITH PARAMETERS):

mkfifo(const char *pathname, mode_t mode)
- pathname : Name/path of the FIFO file to be created
- mode     : Permissions for FIFO (e.g., 0666 for read/write)
- Purpose  : Creates a FIFO special file in the filesystem

open(const char *pathname, int flags)
- pathname : FIFO file name
- flags    : Mode of opening
             O_RDONLY → open FIFO for reading
             O_WRONLY → open FIFO for writing
- Purpose  : Opens FIFO for read or write operation

read(int fd, void *buffer, size_t size)
- fd       : File descriptor of opened FIFO
- buffer  : Memory location where read data is stored
- size    : Maximum number of bytes to read
- Purpose  : Reads data from FIFO into buffer

write(int fd, const void *buffer, size_t size)
- fd       : File descriptor of opened FIFO
- buffer  : Data to be written into FIFO
- size    : Number of bytes to write
- Purpose  : Writes data into FIFO

KEY POINTS:
- FIFO allows communication between unrelated processes
- FIFO exists as a file in the filesystem
- Data flows in FIFO order
- Communication is one-way (unidirectional)
- FIFO blocks until both reader and writer are present

WHY FIFO?
- Communication between independent processes
- Client–server style communication
- Simple IPC using filesystem

IMPORTANT APIs:
mkfifo() -> Create FIFO file
open()   -> Open FIFO
read()   -> Read data from FIFO
write()  -> Write data into FIFO
close()  -> Close FIFO

WHAT THIS PROGRAM DOES (STEP BY STEP):

WRITER PROCESS FLOW:
STEP 1: Creates a FIFO file
STEP 2: Opens FIFO in write mode
STEP 3: Writes a message into FIFO
STEP 4: Closes FIFO

READER PROCESS FLOW:
STEP 1: Opens FIFO in read mode
STEP 2: Reads data from FIFO
STEP 3: Prints received message
STEP 4: Closes FIFO

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

1. Writer writes data into FIFO
2. Reader reads the same data
3. Output will be:
   Reader received message: Hello from FIFO

NOTE:
Run this program in TWO terminals.
- One as writer
- One as reader

=================================================================
*/

#include <stdio.h>      // For printf()
#include <unistd.h>     // For read(), write(), close()
#include <fcntl.h>      // For open()
#include <sys/stat.h>   // For mkfifo()
#include <string.h>     // For strlen()

#define FIFO_NAME "my_fifo"

/*
-----------------------------------------------------------------
MAIN FUNCTION
-----------------------------------------------------------------
This program can act as either:
- Writer
- Reader

Based on user choice.
*/
int main()
{
    int fd;
    char buffer[100];
    int choice;

    /*
    STEP 1: Create FIFO
    -------------------
    mkfifo() creates a named pipe as a file.
    If FIFO already exists, it will not fail.
    */
    mkfifo(FIFO_NAME, 0666);

    /*
    Ask user whether to run as writer or reader
    */
    printf("Enter 1 for Writer, 2 for Reader: ");
    scanf("%d", &choice);

    /*
    WRITER PROCESS
    --------------
    */
    if (choice == 1)
    {
        char message[] = "Hello from FIFO";

        /*
        STEP 2 (Writer): Open FIFO in write mode
        ----------------------------------------
        This will block until a reader opens FIFO.
        */
        fd = open(FIFO_NAME, O_WRONLY);

        /*
        STEP 3 (Writer): Write data
        ---------------------------
        */
        write(fd, message, strlen(message) + 1);

        printf("Writer sent message\n");

        /*
        STEP 4 (Writer): Close FIFO
        */
        close(fd);
    }

    /*
    READER PROCESS
    --------------
    */
    else if (choice == 2)
    {
        /*
        STEP 2 (Reader): Open FIFO in read mode
        ---------------------------------------
        This will block until a writer opens FIFO.
        */
        fd = open(FIFO_NAME, O_RDONLY);

        /*
        STEP 3 (Reader): Read data
        --------------------------
        */
        read(fd, buffer, sizeof(buffer));

        printf("Reader received message: %s\n", buffer);

        /*
        STEP 4 (Reader): Close FIFO
        */
        close(fd);
    }

    return 0;
}

/*
=================================================================
SHORT NOTES – QUICK REVISION
=================================================================

1. FIFO is also called Named Pipe
2. FIFO allows unrelated processes to communicate
3. FIFO exists as a file in filesystem
4. mkfifo() is used to create FIFO
5. FIFO blocks until both reader and writer are ready
6. Data flows in FIFO order
7. FIFO is unidirectional
8. Used in simple client-server models

DEFINITION (IN SIMPLE WORDS):
A FIFO is a special file that allows two independent
processes to send data to each other in order.

REAL-TIME EXAMPLES:
- Logging systems
- Client-server communication
- Inter-process messaging using files

=================================================================
*/

