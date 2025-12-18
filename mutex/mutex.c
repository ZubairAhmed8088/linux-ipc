/*
=================================================================
MUTEX – INTER THREAD SYNCHRONIZATION (IPC)
=================================================================

THIS PROGRAM DEMONSTRATES:
1. What a mutex is in Linux
2. How to initialize a mutex
3. How mutex locks and unlocks work
4. How mutex protects a critical section
5. How race conditions are avoided

DEFINITION:
A mutex (Mutual Exclusion) is a synchronization
mechanism that allows only ONE thread to
access a shared resource at a time.

SYNTAX:
int pthread_mutex_init(pthread_mutex_t *mutex,
                       const pthread_mutexattr_t *attr);

int pthread_mutex_lock(pthread_mutex_t *mutex);

int pthread_mutex_unlock(pthread_mutex_t *mutex);

int pthread_mutex_destroy(pthread_mutex_t *mutex);

SYNTAX EXPLANATION (WITH PARAMETERS):

pthread_mutex_init(pthread_mutex_t *mutex,
                   const pthread_mutexattr_t *attr)
- mutex : Pointer to mutex variable
- attr  : Mutex attributes (NULL for default)
- Purpose: Initializes a mutex before use

pthread_mutex_lock(pthread_mutex_t *mutex)
- mutex : Pointer to initialized mutex
- Purpose: Locks the mutex
           If already locked, thread waits

pthread_mutex_unlock(pthread_mutex_t *mutex)
- mutex : Pointer to locked mutex
- Purpose: Unlocks the mutex
           Allows another thread to enter

pthread_mutex_destroy(pthread_mutex_t *mutex)
- mutex : Pointer to mutex
- Purpose: Releases resources used by mutex

KEY POINTS:
- Mutex provides mutual exclusion
- Only one thread can hold mutex at a time
- Used mainly with threads
- Prevents race conditions
- Simpler than semaphore for single resource

WHY MUTEX?
- Protect shared variables
- Ensure data consistency
- Avoid race conditions in multithreading

IMPORTANT APIs:
pthread_mutex_init()   -> Initialize mutex
pthread_mutex_lock()   -> Lock mutex
pthread_mutex_unlock() -> Unlock mutex
pthread_mutex_destroy()-> Destroy mutex

WHAT THIS PROGRAM DOES (STEP BY STEP):

MAIN FUNCTION FLOW:
STEP 1: Initialize mutex
STEP 2: Create two threads
STEP 3: Threads try to access shared resource
STEP 4: Mutex allows only one thread at a time
STEP 5: Destroy mutex after use

THREAD FUNCTION FLOW:
STEP 1: Lock the mutex
STEP 2: Enter critical section
STEP 3: Update shared variable
STEP 4: Unlock the mutex

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

1. One thread enters critical section
2. Other thread waits until mutex is unlocked
3. Shared value increments safely
4. Output shows ordered access

=================================================================
*/

#include <stdio.h>      // For printf()
#include <pthread.h>    // For pthread APIs
#include <unistd.h>     // For sleep()

pthread_mutex_t mutex;   // Mutex
int shared = 0;          // Shared resource

/*
-----------------------------------------------------------------
THREAD FUNCTION
-----------------------------------------------------------------
This function represents a critical section
protected by a mutex.
*/
void* thread_func(void* arg)
{
    /*
    STEP 1: Lock mutex
    ------------------
    If mutex is already locked,
    thread waits here.
    */
    pthread_mutex_lock(&mutex);

    /*
    STEP 2: Critical section
    ------------------------
    Only ONE thread can execute this code
    at a time.
    */
    shared++;
    printf("Thread %ld entered critical section, shared = %d\n",
           (long)arg, shared);

    sleep(1);  // Simulate work

    /*
    STEP 3: Unlock mutex
    --------------------
    Allows another thread to enter.
    */
    pthread_mutex_unlock(&mutex);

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
    STEP 1: Initialize mutex
    -------------------------
    */
    pthread_mutex_init(&mutex, NULL);

    /*
    STEP 2: Create threads
    ----------------------
    Both threads try to access
    the shared resource.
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
    STEP 4: Destroy mutex
    ----------------------
    */
    pthread_mutex_destroy(&mutex);

    return 0;
}

/*
=================================================================
SHORT NOTES – QUICK REVISION
=================================================================

1. Mutex ensures mutual exclusion
2. Only one thread can lock mutex at a time
3. pthread_mutex_lock() enters critical section
4. pthread_mutex_unlock() exits critical section
5. Used mainly in multithreaded programs
6. Simpler than semaphore
7. Prevents race conditions
8. Protects shared data

DEFINITION (IN SIMPLE WORDS):
A mutex is a lock that allows only one thread
to access shared data at a time.

REAL-TIME EXAMPLES:
- Updating shared counters
- Logging systems
- Thread-safe data structures

=================================================================
*/

