/*
=================================================================
SIGNALS – INTER PROCESS COMMUNICATION (IPC)
=================================================================

THIS PROGRAM DEMONSTRATES:
1. What a signal is in Linux
2. How to register a signal handler using signal()
3. How a process receives a signal
4. How a signal handler is automatically invoked
5. How a process waits for signals using pause()

DEFINITION:
A signal is an asynchronous software interrupt sent
to a process to notify it that a specific event
has occurred.

SYNTAX:
void (*signal(int signum, void (*handler)(int)))(int);

int kill(pid_t pid, int sig);

int raise(int sig);

int pause(void);

SYNTAX EXPLANATION (WITH PARAMETERS):

signal(int signum, void (*handler)(int))
- signum  : Signal number to handle (e.g., SIGUSR1, SIGINT)
- handler : Function to execute when signal is received
- Purpose : Registers a signal handler for a signal

kill(pid_t pid, int sig)
- pid : Process ID to which signal is sent
- sig : Signal number to send
- Purpose : Sends a signal to another process

raise(int sig)
- sig : Signal number
- Purpose : Sends a signal to the calling process itself

pause(void)
- Purpose : Suspends the process until any signal is received

KEY POINTS:
- Signals are asynchronous
- Used only for notification (not data transfer)
- Can interrupt normal program flow
- Each signal has a unique number

COMMON SIGNALS:
SIGINT   -> Interrupt from keyboard (Ctrl + C)
SIGTERM  -> Graceful termination request
SIGKILL  -> Force kill (cannot be handled)
SIGUSR1  -> User-defined signal
SIGUSR2  -> User-defined signal

WHY SIGNALS?
- Stop or terminate processes
- Notify processes about events
- Handle exceptions
- Communication between parent & child

IMPORTANT APIs:
signal() -> Register signal handler
kill()   -> Send signal to another process
raise()  -> Send signal to same process
pause()  -> Wait until a signal arrives

WHAT THIS PROGRAM DOES (STEP BY STEP):

MAIN FUNCTION FLOW:
STEP 1: Registers a signal handler for SIGUSR1
STEP 2: Prints the Process ID (PID)
STEP 3: Enters an infinite loop
STEP 4: Calls pause() and waits for a signal

SIGNAL HANDLER FLOW:
STEP 1: Starts executing when SIGUSR1 is received
STEP 2: Prints the received signal number
STEP 3: Returns control back to main program

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

1. Program prints:
   Process ID (PID): <number>
   Waiting for SIGUSR1 signal...

2. When signal is sent using:
   kill -SIGUSR1 <PID>

3. Output will be:
   Signal received: 10
   SIGUSR1: User-defined signal handled successfully

=================================================================
*/

#include <stdio.h>      // For printf()
#include <unistd.h>     // For getpid(), pause()
#include <signal.h>     // For signal handling

/*
-----------------------------------------------------------------
SIGNAL HANDLER FUNCTION
-----------------------------------------------------------------
This function is automatically called by the OS
when the registered signal is received.
*/
void signal_handler(int signum)
{
    /*
    STEP 1: Handler starts execution
    */
    printf("\nSignal received: %d\n", signum);

    /*
    STEP 2: Check which signal was received
    */
    if (signum == SIGUSR1)
    {
        printf("SIGUSR1: User-defined signal handled successfully\n");
    }

    /*
    STEP 3: Return control back to main()
    */
}

/*
-----------------------------------------------------------------
MAIN FUNCTION
-----------------------------------------------------------------
Program execution starts here.
*/
int main()
{
    /*
    STEP 1: Register signal handler
    -------------------------------
    */
    signal(SIGUSR1, signal_handler);

    /*
    STEP 2: Print process ID
    -----------------------
    */
    printf("Process ID (PID): %d\n", getpid());
    printf("Waiting for SIGUSR1 signal...\n");

    /*
    STEP 3: Wait for signal
    ----------------------
    */
    while (1)
    {
        pause();   // Sleep until a signal arrives
    }

    return 0;
}

/*
=================================================================
SHORT NOTES – QUICK REVISION
=================================================================

1. Signals are asynchronous notifications
2. Used for control, not data transfer
3. SIGKILL cannot be handled or ignored
4. signal() registers handler
5. kill() sends signal to another process
6. pause() waits for signal
7. Handler runs automatically on signal arrival
8. Used in process control and daemons

DEFINITION (IN SIMPLE WORDS):
A signal is a way for the operating system or
another process to inform a running process
that something has happened.

REAL-TIME EXAMPLES:
- Ctrl+C stopping a program
- kill command terminating process
- Parent notifying child process
- Daemon shutdown handling

=================================================================
*/

