/*
=================================================================
MESSAGE QUEUE – INTER PROCESS COMMUNICATION (IPC)
=================================================================

THIS PROGRAM DEMONSTRATES:
1. What a message queue is in Linux
2. How to create a message queue
3. How one process sends a message
4. How another process receives a message
5. How messages are stored in kernel space

DEFINITION:
A message queue is an IPC mechanism that allows
processes to exchange messages in the form of
structured data through the kernel.

SYNTAX:
key_t ftok(const char *pathname, int proj_id);

int msgget(key_t key, int msgflg);

int msgsnd(int msgid, const void *msgp, size_t msgsz, int msgflg);

ssize_t msgrcv(int msgid, void *msgp, size_t msgsz, long msgtyp, int msgflg);

SYNTAX EXPLANATION (WITH PARAMETERS):

ftok(const char *pathname, int proj_id)
- pathname : Existing file path used to generate key
- proj_id  : Project identifier (any integer)
- Purpose  : Generates a unique IPC key

msgget(key_t key, int msgflg)
- key     : Unique key generated using ftok()
- msgflg  : Permissions + flags
            IPC_CREAT → create queue if it does not exist
            0666      → read/write permissions
- Purpose : Creates or accesses a message queue

msgsnd(int msgid, const void *msgp, size_t msgsz, int msgflg)
- msgid  : Message queue identifier
- msgp   : Pointer to message structure
- msgsz  : Size of message data (excluding msg_type)
- msgflg : Flags (0 for default blocking)
- Purpose: Sends a message to the queue

msgrcv(int msgid, void *msgp, size_t msgsz, long msgtyp, int msgflg)
- msgid  : Message queue identifier
- msgp   : Pointer to message structure
- msgsz  : Size of message data to receive
- msgtyp : Message type to receive
- msgflg : Flags (0 for blocking receive)
- Purpose: Receives a message from the queue

KEY POINTS:
- Message queues allow unrelated processes to communicate
- Messages are stored in kernel space
- Messages have a type and data
- Communication is asynchronous
- Order can be controlled using message types

WHY MESSAGE QUEUE?
- Structured communication
- Asynchronous message passing
- No need for processes to run at the same time

IMPORTANT APIs:
ftok()   -> Generate unique key
msgget() -> Create or access message queue
msgsnd() -> Send message
msgrcv() -> Receive message
msgctl() -> Control / delete message queue

WHAT THIS PROGRAM DOES (STEP BY STEP):

SENDER PROCESS FLOW:
STEP 1: Generate a unique key
STEP 2: Create a message queue
STEP 3: Send a message to the queue

RECEIVER PROCESS FLOW:
STEP 1: Access the same message queue
STEP 2: Receive the message
STEP 3: Print received message

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

1. Sender sends message to queue
2. Receiver receives message
3. Output will be:
   Received message: Hello from Message Queue

NOTE:
Run this program in TWO terminals.
- One as sender
- One as receiver

=================================================================
*/

#include <stdio.h>      // For printf()
#include <sys/ipc.h>    // For ftok()
#include <sys/msg.h>    // For msgget(), msgsnd(), msgrcv()
#include <string.h>     // For strcpy()

/*
-----------------------------------------------------------------
MESSAGE STRUCTURE
-----------------------------------------------------------------
Every message must have:
- long message type
- message data
*/
struct message
{
    long msg_type;
    char msg_text[100];
};

/*
-----------------------------------------------------------------
MAIN FUNCTION
-----------------------------------------------------------------
This program can act as either:
- Sender
- Receiver

Based on user choice.
*/
int main()
{
    key_t key;
    int msgid;
    struct message msg;
    int choice;

    /*
    STEP 1: Generate unique key
    ---------------------------
    ftok() generates a key using a file and id.
    */
    key = ftok("msgfile", 65);

    /*
    STEP 2: Create message queue
    ----------------------------
    If queue already exists, it opens it.
    */
    msgid = msgget(key, 0666 | IPC_CREAT);

    /*
    Ask user to choose sender or receiver
    */
    printf("Enter 1 for Sender, 2 for Receiver: ");
    scanf("%d", &choice);

    /*
    SENDER PROCESS
    --------------
    */
    if (choice == 1)
    {
        /*
        STEP 3 (Sender): Prepare message
        */
        msg.msg_type = 1;
        strcpy(msg.msg_text, "Hello from Message Queue");

        /*
        STEP 4 (Sender): Send message
        */
        msgsnd(msgid, &msg, sizeof(msg.msg_text), 0);

        printf("Sender sent message\n");
    }

    /*
    RECEIVER PROCESS
    ----------------
    */
    else if (choice == 2)
    {
        /*
        STEP 3 (Receiver): Receive message
        ----------------------------------
        Receives message of type 1
        */
        msgrcv(msgid, &msg, sizeof(msg.msg_text), 1, 0);

        printf("Received message: %s\n", msg.msg_text);
    }

    return 0;
}

/*
=================================================================
SHORT NOTES – QUICK REVISION
=================================================================

1. Message queue enables message-based IPC
2. Messages are stored in kernel space
3. Works between unrelated processes
4. Each message has a type and data
5. Communication is asynchronous
6. msgget() creates or opens a queue
7. msgsnd() sends message
8. msgrcv() receives message

DEFINITION (IN SIMPLE WORDS):
A message queue is a mechanism where processes
send and receive structured messages through
the operating system.

REAL-TIME EXAMPLES:
- Chat systems
- Logging services
- Job scheduling systems

=================================================================
*/

