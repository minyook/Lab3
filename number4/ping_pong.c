#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// 정적 초기화로 코드를 간결하게 (init/destroy 생략 가능)
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  cond  = PTHREAD_COND_INITIALIZER;

int turn = 0; // 0: 부모 차례, 1: 자식 차례

// 자식 쓰레드 함수
void* child_func(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // 내 차례(1)가 올 때까지 대기
        while (turn != 1) {
            pthread_cond_wait(&cond, &mutex);
        }

        printf("hello child\n");
        sleep(1); 

        turn = 0;               // 부모에게 턴 넘김
        pthread_cond_signal(&cond); // 부모 깨움
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t tid;
    pthread_create(&tid, NULL, child_func, NULL);

    // 부모 쓰레드(메인) 루프
    while (1) {
        pthread_mutex_lock(&mutex);

        // 내 차례(0)가 올 때까지 대기
        while (turn != 0) {
            pthread_cond_wait(&cond, &mutex);
        }

        printf("hello parent\n");
        sleep(1);

        turn = 1;               // 자식에게 턴 넘김
        pthread_cond_signal(&cond); // 자식 깨움
        pthread_mutex_unlock(&mutex);
    }

    pthread_join(tid, NULL); // (무한루프라 도달하진 않음)
    return 0;
}