#include<pthread.h>
#include<stdio.h>

int compteur=0;
pthread_mutex_t verrou= PTHREAD_MUTEX_INITIALIZER;

void *compter(void *arg){
    (void)arg;
    for(int i=0;i<1000000;i++){
        pthread_mutex_lock(&verrou);
        compteur++;
        pthread_mutex_unlock(&verrou);
    }
    return NULL;
}
int main(void ){
    pthread_t t1,t2;
    pthread_create(&t1,NULL,compter,NULL);
    pthread_create(&t2,NULL,compter,NULL);
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    printf("Compteur : %d(attendu:2000000)", compteur);
    return 0;
}