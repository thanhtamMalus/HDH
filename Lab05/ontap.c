/*######################################
# University of Information Technology #
# IT007 Operating System               #
# Nguyen Hoang Thanh Tam, 25521638     #
# File: ontap.c                   #
######################################*/
// gcc ontap.c -o ontap -lpthread -lrt
//
// (a) w = x1*x2      
// (b) v = x3*x4
// (c) y = v*x5       
// (d) z = v*x6
// (e) y = w*y        
// (f) z = w*z
// (g) ans = y+z
//
// Moi lenh chay tren 1 thread. Moi semaphore (khoi tao 0) la 1 tin hieu
// lenh truoc xong thi sem_post, lenh sau can thi sem_wait.
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

int x1 = 1, x2 = 2, x3 = 3, x4 = 4, x5 = 5, x6 = 6;// cac gia tri dau vao
int w, v, y, z, ans;

sem_t sem_w1, sem_w2;// w da tinh xong (cho e va f) 
sem_t sem_v1, sem_v2;//v da tinh xong (cho c va d) 
sem_t sem_c, sem_d;//y (c) va z (d) da tinh xong (cho e va f) 
sem_t sem_e, sem_f;//y (e) va z (f) da tinh xong (cho g) 

void *calc_a(void *arg) { w = x1 * x2; sem_post(&sem_w1); sem_post(&sem_w2); return NULL; }
void *calc_b(void *arg) { v = x3 * x4; sem_post(&sem_v1); sem_post(&sem_v2); return NULL; }

void *calc_c(void *arg) { sem_wait(&sem_v1); y = v * x5; sem_post(&sem_c); return NULL; }
void *calc_d(void *arg) { sem_wait(&sem_v2); z = v * x6; sem_post(&sem_d); return NULL; }

void *calc_e(void *arg) {
    sem_wait(&sem_w1);          
    sem_wait(&sem_c);           
    y = w * y;
    sem_post(&sem_e);
    return NULL;
}

void *calc_f(void *arg) {
    sem_wait(&sem_w2);          
    sem_wait(&sem_d);          
    z = w * z;
    sem_post(&sem_f);
    return NULL;
}

void *calc_g(void *arg) {
    sem_wait(&sem_e);          
    sem_wait(&sem_f);           
    ans = y + z;
    return NULL;
}

int main() {
    void *(*job[7])(void *) = {calc_a, calc_b, calc_c, calc_d, calc_e, calc_f, calc_g};
    sem_t *sem[8] = {&sem_w1, &sem_w2, &sem_v1, &sem_v2, &sem_c, &sem_d, &sem_e, &sem_f};
    pthread_t t[7];
    int i;

    for (i = 0; i < 8; i++) sem_init(sem[i], 0, 0);
    for (i = 6; i >= 0; i--) pthread_create(&t[i], NULL, job[i], NULL); // tao nguoc de thu tinh dong bo 
    for (i = 0; i < 7; i++) pthread_join(t[i], NULL);

    printf("w=%d v=%d y=%d z=%d ans=%d\n", w, v, y, z, ans);
    for (i = 0; i < 8; i++) sem_destroy(sem[i]);
    return 0;
}
