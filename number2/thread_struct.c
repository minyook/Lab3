#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// 쓰레드에게 전달할 데이터 꾸러미
typedef struct {
    int thread_idx;
    char message[20];
    int sleep_time;
} ThreadArgs;

void* thread_function(void* arg) {
    // 1. void*를 원래 구조체 타입으로 캐스팅
    ThreadArgs* my_data = (ThreadArgs*)arg;

    printf("[Thread %d] 메시지: %s (대기시간: %d초)\n", 
            my_data->thread_idx, my_data->message, my_data->sleep_time);
    
    sleep(my_data->sleep_time);
    
    printf("[Thread %d] 종료\n", my_data->thread_idx);
    return NULL;
}

int main() {
    pthread_t t1, t2;
    ThreadArgs args1 = {1, "Hello", 2}; // 1번 쓰레드용 데이터
    ThreadArgs args2 = {2, "World", 1}; // 2번 쓰레드용 데이터

    // 구조체의 주소(&args)를 넘겨줌
    pthread_create(&t1, NULL, thread_function, (void*)&args1);
    pthread_create(&t2, NULL, thread_function, (void*)&args2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}