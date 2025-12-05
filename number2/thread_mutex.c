#include <stdio.h>
#include <pthread.h>

long long sum = 0;
pthread_mutex_t mutex; // 1. 뮤텍스 선언

void* thread_inc(void* arg) {
    for (int i = 0; i < 1000000; i++) {
        // 2. 임계 구역(Critical Section) 진입 전 잠금
        pthread_mutex_lock(&mutex);
        
        sum += 1; // 안전하게 보호받는 구역
        
        // 3. 작업 후 잠금 해제
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    
    // 뮤텍스 초기화
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&t1, NULL, thread_inc, NULL);
    pthread_create(&t2, NULL, thread_inc, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("결과: %lld (기대값: 2000000)\n", sum);
    
    // 뮤텍스 제거
    pthread_mutex_destroy(&mutex);
    return 0;
}