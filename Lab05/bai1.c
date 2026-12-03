/*######################################
# University of Information Technology #
# IT007 Operating System               #
# Nguyen Hoang Thanh Tam, 25521638     #
# File: bai1.c                         #
######################################*/
// Dieu kien: sells <= products <= sells + N (N = 4 so cuoi cua MSSV)
// Bien dich: gcc bai1.c -o bai1 -lpthread -lrt
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define N 1638 //mssv
#define ITER 10000 //so lan lap, tranh no chay vo tan
int sells = 0, products = 0;
sem_t sem_has;//so hang dang co san de ban(products - sells), init 0 
sem_t sem_space;// so cho trong con duoc phep san xuat them, init N 

//ban hang
void *processA(void *arg) {
    for (int i = 0; i < ITER; i++) {
        sem_wait(&sem_has);//phai co hang thi moi ban
        sells++;
        sem_post(&sem_space);   
        printf("A: sells=%d products=%d\n", sells, products);
    }
    return NULL;
}

//lam ra hang
void *processB(void *arg) {          
    for (int i = 0; i < ITER; i++) {
        sem_wait(&sem_space);//products - sells <= N 
        products++;
        sem_post(&sem_has);//bao co hang moi
        printf("B: sells=%d products=%d\n", sells, products);
    }
    return NULL;
}

int main() {
    pthread_t tA, tB;
    sem_init(&sem_has, 0, 0);
    sem_init(&sem_space, 0, N);
    pthread_create(&tA, NULL, processA, NULL);
    pthread_create(&tB, NULL, processB, NULL);
    pthread_join(tA, NULL);
    pthread_join(tB, NULL);
    printf("KET THUC: sells=%d products=%d (sells <= products <= sells+%d)\n", sells, products, N);
    sem_destroy(&sem_has);
    sem_destroy(&sem_space);
    return 0;
}