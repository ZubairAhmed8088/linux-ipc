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
A signal is an asynchronous software interrupt sent to a process
to notify it that a specific event has occurred.

KEY POINTS:
- Signals are NOT used to transfer data
- Signals are used only for notification
- Signals can arrive at any time (asynchronous)
- Each signal has a unique signal number

COMMON SIGNALS:
SIGINT   -> Interrupt from keyboard (Ctrl + C)
SIGTERM  -> Graceful termination request
SIGKILL  -> Force kill (cannot be handled or ignored)
SIGUSR1  -> User-defined signal
SIGUSR2  -> User-defined signal

WHY SIGNALS?
- Stop or terminate processes
- Notify processes about events
- Handle exceptions
- Communication between parent & child

IMPORTANT APIs:
signal()  -> Register signal handler
kill()    -> Send signal to another process
raise()   -> Send signal to same process
pause()   -> Wait until a signal arrives

WHAT THIS PROGRAM DOES (STEP BY STEP):

MAIN FUNCTION FLOW:
STEP 1: Registers a signal handler for SIGUSR1  
STEP 2: Prints the Process ID (PID)  
STEP 3: Enters an infinite loop  
STEP 4: Calls pause() and waits for a signal  

SIGNAL HANDLER FLOW:
STEP 1: Starts executing when SIGUSR1 is received  
STEP 2: Checks which signal was received  
STEP 3: Returns control back to the main program  

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

1. When the program starts, it prints:
   Process ID (PID): <some_number>
   Waiting for SIGUSR1 signal...

2. The program then waits and shows no output.

3. When SIGUSR1 is sent using:
   kill -SIGUSR1 <PID>

4. The output will be:
   Signal received: 10
   SIGUSR1: User-defined signal handled successfully

5. After printing this, the program continues
   waiting for the next signal.

=================================================================
*/

#include <stdio.h>      // Used for printing messages on screen
#include <unistd.h>     // Used for getpid() and pause()
#include <signal.h>     // Used for signal handling functions

/*
-----------------------------------------------------------------
SIGNAL HANDLER FUNCTION
-----------------------------------------------------------------
Think of this function as:
"What should the process do WHEN a signal comes?"

IMPORTANT:
- This function is NOT called from main()
- The operating system calls it automatically
*/
void signal_handler(int signum)
{
    /*
    STEP 1:
    This function starts executing as soon as
    the process receives a signal.
    */

    printf("\nSignal received: %d\n", signum);

    /*
    STEP 2:
    Check which signal was received.
    Here, we are only interested in SIGUSR1.
    */
    if (signum == SIGUSR1)
    {
        printf("SIGUSR1: User-defined signal handled successfully\n");
    }

    /*
    STEP 3:
    After this function finishes,
    control goes back to the main program.
    */
}

/*
-----------------------------------------------------------------
MAIN FUNCTION
-----------------------------------------------------------------
This is where the program starts running.

We will do things in very small steps.
*/
int main()
{
    /*
    STEP 1: Register signal handler
    --------------------------------
    We tell the OS:
    "If this process receives SIGUSR1,
     call signal_handler() for me."
    */
    signal(SIGUSR1, signal_handler);

    /*
    STEP 2: Print Process ID (PID)
    ------------------------------
    Every running program has a unique PID.
    Another process uses this PID to send a signal.
    */
    printf("Process ID (PID): %d\n", getpid());
    printf("Waiting for SIGUSR1 signal...\n");

    /*
    STEP 3: Wait for signal
    -----------------------
    The process now does NOTHING.
    It simply waits.

    pause():
    - Stops execution
    - Uses no CPU
    - Wakes up only when a signal arrives
    */
    while (1)
    {
        pause();   // Program sleeps here until signal is received

        /*
        STEP 4:
        When a signal arrives:
        - pause() returns
        - signal_handler() runs
        - After handler finishes, loop continues
        */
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
A signal is a way for the operating system or another process
to inform a running process that something has happened and
an action is required.

REAL-TIME EXAMPLES:
- Ctrl+C generates SIGINT
- kill command sends SIGTERM
- Parent process signaling child
- Daemon shutdown handling

=================================================================
*/

