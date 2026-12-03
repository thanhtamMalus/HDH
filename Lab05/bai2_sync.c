/*######################################
# University of Information Technology #
# IT007 Operating System               #
# Nguyen Hoang Thanh Tam, 25521638     #
# File: bai2_sync.c (dong bo semaphore)#
######################################*/
// gcc bai2_sync.c -o bai2_sync -lpthread -lrt
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define n 100
int a[n];
int count = 0;
sem_t mutex; 

void *producer(void *arg) {
    while (1) {
        int v = rand() % 100;
        sem_wait(&mutex);
        if (count < n) {            
            a[count++] = v;
            printf("Add %d -> so phan tu: %d\n", v, count);
        }
        sem_post(&mutex);
        usleep(rand() % 1000);
    }
}

void *consumer(void *arg) {
    while (1) {
        sem_wait(&mutex);
        if (count > 0) {
            int v = a[--count];
            printf("Remove %d -> so phan tu: %d\n", v, count);
        } else
            printf("Nothing in array a\n");
        sem_post(&mutex);
        usleep(rand() % 1000);
    }
}

int main() {
    pthread_t t1, t2;
    sem_init(&mutex, 0, 1);
    pthread_create(&t1, NULL, producer, NULL);
    pthread_create(&t2, NULL, consumer, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    sem_destroy(&mutex);
    return 0;
}