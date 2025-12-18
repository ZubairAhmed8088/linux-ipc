/*
=================================================================
SHARED MEMORY – INTER PROCESS COMMUNICATION (IPC)
=================================================================

THIS PROGRAM DEMONSTRATES:
1. What shared memory is in Linux
2. How to create a shared memory segment
3. How one process writes data into shared memory
4. How another process reads data from shared memory
5. Why shared memory is the fastest IPC mechanism

DEFINITION:
Shared memory is an IPC mechanism that allows
multiple processes to access the same memory
region for data exchange.

SYNTAX:
key_t ftok(const char *pathname, int proj_id);

int shmget(key_t key, size_t size, int shmflg);

void *shmat(int shmid, const void *shmaddr, int shmflg);

int shmdt(const void *shmaddr);

int shmctl(int shmid, int cmd, struct shmid_ds *buf);

SYNTAX EXPLANATION (WITH PARAMETERS):

ftok(const char *pathname, int proj_id)
- pathname : Existing file path used to generate key
- proj_id  : Project identifier (any integer)
- Purpose  : Generates a unique IPC key

shmget(key_t key, size_t size, int shmflg)
- key     : Unique key generated using ftok()
- size    : Size of shared memory in bytes
- shmflg  : Permissions + flags
            IPC_CREAT → create segment if not exists
            0666      → read/write permissions
- Purpose : Creates or accesses shared memory segment

shmat(int shmid, const void *shmaddr, int shmflg)
- shmid   : Shared memory identifier
- shmaddr : Address to attach (NULL lets OS decide)
- shmflg  : Flags (0 for read/write access)
- Purpose : Attaches shared memory to process address space

shmdt(const void *shmaddr)
- shmaddr : Address of attached shared memory
- Purpose : Detaches shared memory from process

shmctl(int shmid, int cmd, struct shmid_ds *buf)
- shmid   : Shared memory identifier
- cmd     : Control command (e.g., IPC_RMID to delete)
- buf     : Metadata structure (can be NULL)
- Purpose : Controls or removes shared memory segment

KEY POINTS:
- Shared memory is the fastest IPC mechanism
- Data is not copied between processes
- Processes directly access same memory
- Synchronization is required to avoid race conditions

WHY SHARED MEMORY?
- High-speed data exchange
- Large data transfer
- Performance-critical applications

IMPORTANT APIs:
ftok()   -> Generate unique key
shmget() -> Create shared memory segment
shmat()  -> Attach shared memory
shmdt()  -> Detach shared memory
shmctl() -> Control / delete shared memory

WHAT THIS PROGRAM DOES (STEP BY STEP):

WRITER PROCESS FLOW:
STEP 1: Generate a unique key
STEP 2: Create a shared memory segment
STEP 3: Attach shared memory
STEP 4: Write data into shared memory
STEP 5: Detach shared memory

READER PROCESS FLOW:
STEP 1: Access the same shared memory
STEP 2: Attach shared memory
STEP 3: Read data from shared memory
STEP 4: Print received data
STEP 5: Detach shared memory

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

1. Writer writes data into shared memory
2. Reader reads the same data
3. Output will be:
   Data read from shared memory: Hello from Shared Memory

NOTE:
Run this program in TWO terminals.
- One as writer
- One as reader

=================================================================
*/

#include <stdio.h>      // For printf()
#include <sys/ipc.h>    // For ftok()
#include <sys/shm.h>    // For shmget(), shmat(), shmdt()
#include <string.h>     // For strcpy()

#define SHM_SIZE 1024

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
    key_t key;
    int shmid;
    char *data;
    int choice;

    /*
    STEP 1: Generate unique key
    ---------------------------
    */
    key = ftok("shmfile", 65);

    /*
    STEP 2: Create shared memory segment
    ------------------------------------
    */
    shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);

    /*
    Ask user to choose writer or reader
    */
    printf("Enter 1 for Writer, 2 for Reader: ");
    scanf("%d", &choice);

    /*
    WRITER PROCESS
    --------------
    */
    if (choice == 1)
    {
        /*
        STEP 3 (Writer): Attach shared memory
        -------------------------------------
        */
        data = (char *)shmat(shmid, NULL, 0);

        /*
        STEP 4 (Writer): Write data
        ---------------------------
        */
        strcpy(data, "Hello from Shared Memory");
        printf("Writer wrote data to shared memory\n");

        /*
        STEP 5 (Writer): Detach shared memory
        -------------------------------------
        */
        shmdt(data);
    }

    /*
    READER PROCESS
    --------------
    */
    else if (choice == 2)
    {
        /*
        STEP 3 (Reader): Attach shared memory
        -------------------------------------
        */
        data = (char *)shmat(shmid, NULL, 0);

        /*
        STEP 4 (Reader): Read data
        --------------------------
        */
        printf("Data read from shared memory: %s\n", data);

        /*
        STEP 5 (Reader): Detach shared memory
        -------------------------------------
        */
        shmdt(data);
    }

    return 0;
}

/*
=================================================================
SHORT NOTES – QUICK REVISION
=================================================================

1. Shared memory is fastest IPC
2. Data is shared, not copied
3. Works between unrelated processes
4. Requires synchronization mechanisms
5. shmget() creates memory segment
6. shmat() attaches memory
7. shmdt() detaches memory
8. Used in high-performance systems

DEFINITION (IN SIMPLE WORDS):
Shared memory allows multiple processes
to directly access the same memory area
for very fast data exchange.

REAL-TIME EXAMPLES:
- Database caching
- Multimedia applications
- High-performance servers

=================================================================
*/

