/*
=================================================================
LINUX IPC MECHANISMS – CONSOLIDATED DEMONSTRATION PROGRAM
=================================================================

THIS PROGRAM DEMONSTRATES:
1. Signals        – Asynchronous notification
2. Pipe           – Parent-child communication
3. Message Queue  – Message-based IPC
4. Shared Memory  – Fast memory sharing
5. Semaphore      – Synchronization
6. Mutex          – Mutual exclusion
7. Socket         – Client-server IPC (conceptual)

DEFINITION:
Inter-Process Communication (IPC) is a set of
mechanisms provided by Linux that allows
processes and threads to communicate and
synchronize with each other.

SYNTAX:
signal(int signum, void (*handler)(int));
pipe(int fd[2]);
msgget(key_t key, int msgflg);
shmget(key_t key, size_t size, int shmflg);
sem_init(sem_t *sem, int pshared, unsigned int value);
pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr);
socket(int domain, int type, int protocol);

SYNTAX EXPLANATION (WITH PARAMETERS):

signal(int signum, void (*handler)(int))
- signum  : Signal number
- handler : Function executed on signal arrival
- Purpose : Registers signal handler

pipe(int fd[2])
- fd[0] : Read end
- fd[1] : Write end
- Purpose: Creates unidirectional data channel

msgget(key_t key, int msgflg)
- key    : Unique IPC key
- msgflg : Permissions and flags
- Purpose: Creates or accesses message queue

shmget(key_t key, size_t size, int shmflg)
- key    : Unique IPC key
- size   : Shared memory size
- shmflg : Permissions and flags
- Purpose: Creates shared memory segment

sem_init(sem_t *sem, int pshared, unsigned int value)
- sem     : Semaphore variable
- pshared : Thread or process sharing
- value   : Initial value
- Purpose : Initializes semaphore

pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr)
- mutex : Mutex variable
- attr  : Mutex attributes
- Purpose: Initializes mutex

socket(int domain, int type, int protocol)
- domain   : AF_UNIX / AF_INET
- type     : SOCK_STREAM / SOCK_DGRAM
- protocol : Default protocol
- Purpose  : Creates socket endpoint

KEY POINTS:
- Different IPCs serve different purposes
- Some are for data transfer, some for synchronization
- Selection depends on performance and design needs
- IPCs can be combined in real systems

WHY IPC?
- Process communication
- Resource sharing
- Synchronization
- Client-server systems

IMPORTANT APIs:
signal()      -> Signal handling
pipe()        -> Pipe communication
msgsnd()      -> Message queue send
shmat()       -> Shared memory attach
sem_wait()    -> Semaphore lock
pthread_mutex_lock() -> Mutex lock
socket()      -> Socket creation

WHAT THIS PROGRAM DOES (STEP BY STEP):

STEP 1: Demonstrates signal handling using raise()
STEP 2: Demonstrates pipe between parent and child
STEP 3: Demonstrates message queue send & receive
STEP 4: Demonstrates shared memory write & read
STEP 5: Demonstrates semaphore & mutex synchronization
STEP 6: Explains socket usage conceptually

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

Signal received
Pipe data received
Message queue data received
Shared memory data read
Thread-safe increment using semaphore and mutex

NOTE:
This is a DEMONSTRATION program.
In real systems, IPCs are used selectively
based on requirements.

=================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>

/* ---------------- SIGNAL ---------------- */
void sig_handler(int sig)
{
    printf("Signal received: %d\n", sig);
}

/* ---------------- PIPE ---------------- */
void pipe_demo()
{
    int fd[2];
    char buf[50];

    pipe(fd);

    if (fork() == 0)
    {
        close(fd[1]);
        read(fd[0], buf, sizeof(buf));
        printf("Pipe received: %s\n", buf);
        close(fd[0]);
    }
    else
    {
        close(fd[0]);
        write(fd[1], "Hello Pipe", 11);
        close(fd[1]);
        wait(NULL);
    }
}

/* ---------------- MESSAGE QUEUE ---------------- */
struct msg {
    long type;
    char text[50];
};

void mq_demo()
{
    key_t key = ftok("ipc", 65);
    int id = msgget(key, 0666 | IPC_CREAT);

    struct msg m = {1, "Hello MQ"};
    msgsnd(id, &m, sizeof(m.text), 0);
    msgrcv(id, &m, sizeof(m.text), 1, 0);

    printf("Message Queue received: %s\n", m.text);
}

/* ---------------- SHARED MEMORY ---------------- */
void shm_demo()
{
    key_t key = ftok("ipc", 75);
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);

    char *data = (char *)shmat(shmid, NULL, 0);
    strcpy(data, "Hello Shared Memory");
    printf("Shared Memory read: %s\n", data);
    shmdt(data);
}

/* ---------------- SEMAPHORE + MUTEX ---------------- */
sem_t sem;
pthread_mutex_t mutex;
int shared = 0;

void* thread_func(void* arg)
{
    sem_wait(&sem);
    pthread_mutex_lock(&mutex);

    shared++;
    printf("Thread updated shared = %d\n", shared);

    pthread_mutex_unlock(&mutex);
    sem_post(&sem);
    return NULL;
}

/* ---------------- MAIN ---------------- */
int main()
{
    signal(SIGUSR1, sig_handler);
    raise(SIGUSR1);

    pipe_demo();
    mq_demo();
    shm_demo();

    sem_init(&sem, 0, 1);
    pthread_mutex_init(&mutex, NULL);

    pthread_t t1, t2;
    pthread_create(&t1, NULL, thread_func, NULL);
    pthread_create(&t2, NULL, thread_func, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    sem_destroy(&sem);
    pthread_mutex_destroy(&mutex);

    return 0;
}

/*
=================================================================
SHORT NOTES – QUICK REVISION
=================================================================

1. Signals → Notification
2. Pipe → Parent-child data
3. Message Queue → Structured messages
4. Shared Memory → Fast IPC
5. Semaphore → Synchronization
6. Mutex → Mutual exclusion
7. Socket → Client-server IPC

DEFINITION (IN SIMPLE WORDS):
IPC allows programs to talk to each other
and coordinate safely inside Linux.

REAL-TIME EXAMPLES:
- Daemons
- Servers
- Embedded systems
- Operating systems

=================================================================
*/

