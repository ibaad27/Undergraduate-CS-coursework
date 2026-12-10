/********************************************************************
CSCI 480 - Programming Assignment 5 - Spring 2026
Programmer: Syed Mohammed Ibaad Ul Haq
Section: 1
Date Due: 4/12/26

Purpose:
This program solves the readers-writers problem using POSIX threads
and semaphores. It creates multiple reader and writer threads that
share a global string and synchronizes their access correctly.
*********************************************************************/

#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>

//global shared data
char shared_string[256] = "All work and no play makes Jack a dull boy.";

sem_t rw_sem;   //used by both readers and writers
sem_t cs_sem;   //used for protecting critical sections of readers
int read_count = 0;

//function prototypes
void *reader(void *param);
void *writer(void *param);

/***************************************************************
Function: main

use:      entry point of the program. initializes semaphores,
          creates reader and writer threads based on command line
          arguments, waits for all threads to finish, and cleans
          up resources.

arguments: 1. argc - number of command line arguments
           2. argv - array of command line argument strings

returns:  0 on success, 1 on error
***************************************************************/
int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <num_readers> <num_writers>\n", argv[0]);
        return 1;
    }

    int numReaders = atoi(argv[1]);
    int numWriters = atoi(argv[2]);

    if (numReaders < 0 || numWriters < 0)
    {
        fprintf(stderr, "Arguments must be non-negative integers.\n");
        return 1;
    }

    printf("*** Reader-Writer Problem Simulation ***\n");
    printf("Number of reader threads: %d\n", numReaders);
    printf("Number of writer threads: %d\n", numWriters);
    fflush(stdout);

    //initialize semaphores
    if (sem_init(&rw_sem, 0, 1) != 0)
    {
        perror("sem_init rw_sem");
        return 1;
    }

    if (sem_init(&cs_sem, 0, 1) != 0)
    {
        perror("sem_init cs_sem");
        sem_destroy(&rw_sem);
        return 1;
    }

    //allocate arrays for thread ids
    pthread_t *readerThreads = new pthread_t[numReaders];
    pthread_t *writerThreads = new pthread_t[numWriters];
    int *readerIds = new int[numReaders];
    int *writerIds = new int[numWriters];

    //create reader threads
    for (int i = 0; i < numReaders; i++)
    {
        readerIds[i] = i;

        if (pthread_create(&readerThreads[i], NULL, reader, &readerIds[i]) != 0)
        {
            perror("pthread_create reader");
            delete[] readerThreads;
            delete[] writerThreads;
            delete[] readerIds;
            delete[] writerIds;
            sem_destroy(&rw_sem);
            sem_destroy(&cs_sem);
            return 1;
        }
    }

    //create writer threads
    for (int i = 0; i < numWriters; i++)
    {
        writerIds[i] = i;

        if (pthread_create(&writerThreads[i], NULL, writer, &writerIds[i]) != 0)
        {
            perror("pthread_create writer");
            delete[] readerThreads;
            delete[] writerThreads;
            delete[] readerIds;
            delete[] writerIds;
            sem_destroy(&rw_sem);
            sem_destroy(&cs_sem);
            return 1;
        }
    }

    //join reader threads
    for (int i = 0; i < numReaders; i++)
    {
        if (pthread_join(readerThreads[i], NULL) != 0)
        {
            perror("pthread_join reader");
        }
    }

    //join writer threads
    for (int i = 0; i < numWriters; i++)
    {
        if (pthread_join(writerThreads[i], NULL) != 0)
        {
            perror("pthread_join writer");
        }
    }

    printf("All threads are done. \n");
    fflush(stdout);

    //clean up allocated memory
    delete[] readerThreads;
    delete[] writerThreads;
    delete[] readerIds;
    delete[] writerIds;

    //destroy semaphores
    if (sem_destroy(&rw_sem) != 0)
    {
        perror("sem_destroy rw_sem");
    }

    if (sem_destroy(&cs_sem) != 0)
    {
        perror("sem_destroy cs_sem");
    }

    printf("Resources cleaned up. \n");
    fflush(stdout);

    return 0;
}

/***************************************************************
Function: reader

use:      the reader thread function. reads from the shared string
          and prints its contents. uses semaphores to manage access
          with the read_count variable to allow concurrent readers
          while blocking writers.

arguments: 1. param - void pointer to the reader's integer id

returns:  nothing (void pointer, exits via pthread_exit)
***************************************************************/
void *reader(void *param)
{
    int id = *((int *)param);

    while (true)
    {
        //lock cs_sem to safely increment read_count
        if (sem_wait(&cs_sem) != 0)
        {
            perror("sem_wait cs_sem");
            pthread_exit(NULL);
        }

        read_count++;
        printf("read_count increments to: %d.\n", read_count);
        fflush(stdout);

        //if first reader, lock rw_sem to block writers
        if (read_count == 1)
        {
            if (sem_wait(&rw_sem) != 0)
            {
                perror("sem_wait rw_sem");
                sem_post(&cs_sem);
                pthread_exit(NULL);
            }
        }

        //release cs_sem after updating read_count
        if (sem_post(&cs_sem) != 0)
        {
            perror("sem_post cs_sem");
            pthread_exit(NULL);
        }

        //read and print the shared string
        printf("reader %d is reading ... content : %s\n", id, shared_string);
        fflush(stdout);

        //check if the string is empty
        bool done = (strlen(shared_string) == 0);

        //lock cs_sem to safely decrement read_count
        if (sem_wait(&cs_sem) != 0)
        {
            perror("sem_wait cs_sem");
            pthread_exit(NULL);
        }

        read_count--;
        printf("read_count decrements to: %d.\n", read_count);
        fflush(stdout);

        //if last reader, unlock rw_sem so writers can proceed
        if (read_count == 0)
        {
            if (sem_post(&rw_sem) != 0)
            {
                perror("sem_post rw_sem");
                sem_post(&cs_sem);
                pthread_exit(NULL);
            }
        }

        //release cs_sem after updating read_count
        if (sem_post(&cs_sem) != 0)
        {
            perror("sem_post cs_sem");
            pthread_exit(NULL);
        }

        //if string was empty, exit the loop
        if (done)
        {
            printf("reader %d is exiting ...\n", id);
            fflush(stdout);
            break;
        }

        //sleep for 1 second between iterations
        sleep(1);
    }

    pthread_exit(NULL);
}

/***************************************************************
Function: writer

use:      the writer thread function. writes to the shared string
          by chopping the last character each iteration. uses the
          rw_sem semaphore for mutual exclusion with other writers
          and all readers.

arguments: 1. param - void pointer to the writer's integer id

returns:  nothing (void pointer, exits via pthread_exit)
***************************************************************/
void *writer(void *param)
{
    int id = *((int *)param);

    while (true)
    {
        //wait on rw_sem for exclusive access
        if (sem_wait(&rw_sem) != 0)
        {
            perror("sem_wait rw_sem");
            pthread_exit(NULL);
        }

        //if string is already empty, release and exit
        if (strlen(shared_string) == 0)
        {
            if (sem_post(&rw_sem) != 0)
            {
                perror("sem_post rw_sem");
            }

            printf("writer %d is exiting ...\n", id);
            fflush(stdout);
            break;
        }

        printf("writer %d is writing ...\n", id);
        fflush(stdout);

        //chop the last character of the shared string
        size_t len = strlen(shared_string);
        if (len > 0)
        {
            shared_string[len - 1] = '\0';
        }

        //release rw_sem after writing
        if (sem_post(&rw_sem) != 0)
        {
            perror("sem_post rw_sem");
            pthread_exit(NULL);
        }

        //sleep for 1 second between iterations
        sleep(1);
    }

    pthread_exit(NULL);
}