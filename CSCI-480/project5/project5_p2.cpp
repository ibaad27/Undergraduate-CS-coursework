/********************************************************************
CSCI 480 - Programming Assignment 5 Part 2 (Extra Credit) - Spring 2026
Programmer: Syed Mohammed Ibaad Ul Haq
Section: 1
Date Due: 4/12/26

Purpose:
This program solves the extra-credit part of the readers-writers
problem using POSIX threads and semaphores. It uses one reader and
multiple writers with strict alternation between writing and reading.
*********************************************************************/

#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>

//global shared data
char shared_string[256] = "All work and no play makes Jack a dull boy.";

sem_t can_write;
sem_t can_read;

int total_writers = 0;
int waiting_writers = 0;

//function prototypes
void *reader_p2(void *param);
void *writer_p2(void *param);

/***************************************************************
Function: main

use:      entry point of the program. initializes semaphores,
          creates one reader thread and multiple writer threads
          based on command line arguments, waits for all threads
          to finish, and cleans up resources.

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

    if (numReaders != 1)
    {
        fprintf(stderr, "Part 2 requires exactly 1 reader.\n");
        return 1;
    }

    total_writers = numWriters;

    printf("*** Reader-Writer Problem Simulation ***\n");
    printf("Number of reader threads: %d\n", numReaders);
    printf("Number of writer threads: %d\n", numWriters);
    fflush(stdout);

    //initialize first semaphore to 1 (writers can start)
    if (sem_init(&can_write, 0, 1) != 0)
    {
        perror("sem_init can_write");
        return 1;
    }

    //initialize second semaphore to 0 (reader waits for writer)
    if (sem_init(&can_read, 0, 0) != 0)
    {
        perror("sem_init can_read");
        sem_destroy(&can_write);
        return 1;
    }

    //allocate arrays for thread ids
    pthread_t *readerThreads = new pthread_t[numReaders];
    pthread_t *writerThreads = new pthread_t[numWriters];
    int *readerIds = new int[numReaders];
    int *writerIds = new int[numWriters];

    //create reader thread
    for (int i = 0; i < numReaders; i++)
    {
        readerIds[i] = i;

        if (pthread_create(&readerThreads[i], NULL, reader_p2, &readerIds[i]) != 0)
        {
            perror("pthread_create reader_p2");
            delete[] readerThreads;
            delete[] writerThreads;
            delete[] readerIds;
            delete[] writerIds;
            sem_destroy(&can_write);
            sem_destroy(&can_read);
            return 1;
        }
    }

    //create writer threads
    for (int i = 0; i < numWriters; i++)
    {
        writerIds[i] = i;

        if (pthread_create(&writerThreads[i], NULL, writer_p2, &writerIds[i]) != 0)
        {
            perror("pthread_create writer_p2");
            delete[] readerThreads;
            delete[] writerThreads;
            delete[] readerIds;
            delete[] writerIds;
            sem_destroy(&can_write);
            sem_destroy(&can_read);
            return 1;
        }
    }

    //join reader thread
    for (int i = 0; i < numReaders; i++)
    {
        if (pthread_join(readerThreads[i], NULL) != 0)
        {
            perror("pthread_join reader_p2");
        }
    }

    //join writer threads
    for (int i = 0; i < numWriters; i++)
    {
        if (pthread_join(writerThreads[i], NULL) != 0)
        {
            perror("pthread_join writer_p2");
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
    if (sem_destroy(&can_write) != 0)
    {
        perror("sem_destroy can_write");
    }

    if (sem_destroy(&can_read) != 0)
    {
        perror("sem_destroy can_read");
    }

    printf("Resources cleaned up. \n");
    fflush(stdout);

    return 0;
}

/***************************************************************
Function: reader_p2

use:      the reader thread function for part 2. waits on the
          can_read semaphore, reads and prints the shared string,
          then signals can_write so a writer can proceed. when
          the string is empty, it wakes all waiting writers
          before exiting.

arguments: 1. param - void pointer to the reader's integer id

returns:  nothing (void pointer, exits via pthread_exit)
***************************************************************/
void *reader_p2(void *param)
{
    int id = *((int *)param);

    while (true)
    {
        //wait for a writer to finish writing
        if (sem_wait(&can_read) != 0)
        {
            perror("sem_wait can_read");
            pthread_exit(NULL);
        }

        //read and print the shared string
        printf("reader %d is reading ... content : %s\n", id, shared_string);
        fflush(stdout);

        //if string is empty, wake waiting writers and exit
        if (strlen(shared_string) == 0)
        {
            printf("reader %d is exiting ...\n", id);
            fflush(stdout);

            //calculate how many writers are still waiting
            int still_waiting = total_writers - 1;
            if (still_waiting > 0)
            {
                printf("There are still %d writers waiting on the semaphore...\n", still_waiting);
                fflush(stdout);
            }

            //wake up all waiting writers so they can exit
            for (int i = 0; i < total_writers; i++)
            {
                sem_post(&can_write);
            }

            break;
        }

        //signal a writer that it can proceed
        if (sem_post(&can_write) != 0)
        {
            perror("sem_post can_write");
            pthread_exit(NULL);
        }

        //sleep for 1 second between iterations
        sleep(1);
    }

    pthread_exit(NULL);
}

/***************************************************************
Function: writer_p2

use:      the writer thread function for part 2. waits on the
          can_write semaphore for exclusive access, writes to the
          shared string by chopping the last character, then
          signals can_read so the reader can display the update.

arguments: 1. param - void pointer to the writer's integer id

returns:  nothing (void pointer, exits via pthread_exit)
***************************************************************/
void *writer_p2(void *param)
{
    int id = *((int *)param);

    while (true)
    {
        //wait for permission to write
        if (sem_wait(&can_write) != 0)
        {
            perror("sem_wait can_write");
            pthread_exit(NULL);
        }

        //if string is already empty, exit
        if (strlen(shared_string) == 0)
        {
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

        //signal the reader that writing is done
        if (sem_post(&can_read) != 0)
        {
            perror("sem_post can_read");
            pthread_exit(NULL);
        }

        //sleep for 1 second between iterations
        sleep(1);
    }

    pthread_exit(NULL);
}