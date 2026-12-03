/*######################################
# University of Information Technology #
# IT007 Operating System               #
# Nguyen Hoang Thanh Tam, 25521638     #
# File: bai2_unsync.c (chua dong bo)  #
######################################*/
// gcc bai2_unsync.c -o bai2_unsync -lpthread
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define n 100
int a[n];
int count = 0;  

void *producer(void *arg) {
    while (1) {
        int v = rand() % 100;
        a[count] = v;           
        usleep(rand() % 1000);    
        count++;
        printf("Add %d -> so phan tu: %d\n", v, count);
    }
}

void *consumer(void *arg) {
    while (1) {
        if (count > 0) {
            int v = a[count - 1]; 
            usleep(rand() % 1000);
            count--;
            printf("Remove %d -> so phan tu: %d\n", v, count);
        } else
            printf("Nothing in array a\n");
    }
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, producer, NULL);
    pthread_create(&t2, NULL, consumer, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}