/*
=================================================================
SEMAPHORE – INTER PROCESS / THREAD COMMUNICATION (IPC)
=================================================================

THIS PROGRAM DEMONSTRATES:
1. What a semaphore is in Linux
2. How to initialize a semaphore
3. How semaphore controls access to shared resource
4. How wait (lock) and post (unlock) work
5. How race conditions are avoided

DEFINITION:
A semaphore is a synchronization mechanism used
to control access to a shared resource by
multiple processes or threads.

KEY POINTS:
- Semaphore is used for synchronization
- It controls access to critical section
- Can be binary or counting semaphore
- Prevents race conditions
- Works with processes or threads

WHY SEMAPHORE?
- Protect shared resources
- Avoid race conditions
- Coordinate multiple executions

IMPORTANT APIs:
sem_init()  -> Initialize semaphore
sem_wait()  -> Lock / wait
sem_post()  -> Unlock / signal
sem_destroy() -> Destroy semaphore

WHAT THIS PROGRAM DOES (STEP BY STEP):

MAIN FUNCTION FLOW:
STEP 1: Initialize semaphore with value 1
STEP 2: Create two threads
STEP 3: Threads try to access shared resource
STEP 4: Semaphore allows only one thread at a time
STEP 5: Threads release semaphore after use

THREAD FUNCTION FLOW:
STEP 1: Wait on semaphore (lock)
STEP 2: Enter critical section
STEP 3: Access shared resource
STEP 4: Post semaphore (unlock)

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

1. One thread enters critical section
2. Other thread waits
3. Threads execute one after another
4. Output shows controlled access

=================================================================
*/

#include <stdio.h>      // For printf()
#include <pthread.h>    // For pthread_create()
#include <semaphore.h>  // For semaphore functions
#include <unistd.h>     // For sleep()

sem_t sem;        // Semaphore
int shared = 0;   // Shared resource

/*
-----------------------------------------------------------------
THREAD FUNCTION
-----------------------------------------------------------------
This function represents a critical section
protected by a semaphore.
*/
void* thread_func(void* arg)
{
    /*
    STEP 1: Wait (lock semaphore)
    -----------------------------
    If semaphore value is 0, thread waits.
    If value is >0, it decrements and enters.
    */
    sem_wait(&sem);

    /*
    STEP 2: Critical section
    ------------------------
    Only ONE thread can execute this block
    at a time.
    */
    shared++;
    printf("Thread %ld entered critical section, shared = %d\n",
           (long)arg, shared);

    sleep(1);  // Simulate work

    /*
    STEP 3: Post (unlock semaphore)
    --------------------------------
    Increments semaphore value and allows
    another thread to enter.
    */
    sem_post(&sem);

    return NULL;
}

/*
-----------------------------------------------------------------
MAIN FUNCTION
-----------------------------------------------------------------
Program execution starts here.
*/
int main()
{
    pthread_t t1, t2;

    /*
    STEP 1: Initialize semaphore
    -----------------------------
    Value = 1 → Binary semaphore
    */
    sem_init(&sem, 0, 1);

    /*
    STEP 2: Create threads
    ----------------------
    Both threads will try to access
    shared resource.
    */
    pthread_create(&t1, NULL, thread_func, (void*)1);
    pthread_create(&t2, NULL, thread_func, (void*)2);

    /*
    STEP 3: Wait for threads to finish
    ----------------------------------
    */
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    /*
    STEP 4: Destroy semaphore
    --------------------------
    */
    sem_destroy(&sem);

    return 0;
}

/*
=================================================================
SHORT NOTES – QUICK REVISION
=================================================================

1. Semaphore is used for synchronization
2. Prevents race conditions
3. sem_wait() locks resource
4. sem_post() unlocks resource
5. Binary semaphore acts like mutex
6. Counting semaphore manages multiple resources
7. Used with threads or processes
8. Critical section protected using semaphore

DEFINITION (IN SIMPLE WORDS):
A semaphore is a mechanism that controls
how many threads or processes can access
a shared resource at the same time.

REAL-TIME EXAMPLES:
- Printer access
- Database connection pool
- Resource management systems

=================================================================
*/

