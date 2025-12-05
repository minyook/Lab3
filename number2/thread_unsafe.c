#include <stdio.h>
#include <pthread.h>

long long sum = 0; // 공유 변수

void* thread_inc(void* arg) {
    for (int i = 0; i < 1000000; i++) {
        sum += 1; // 문제 발생 지점! (Read -> Modify -> Write가 원자적이지 않음)
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;

    pthread_create(&t1, NULL, thread_inc, NULL);
    pthread_create(&t2, NULL, thread_inc, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("결과: %lld (기대값: 2000000)\n", sum);
    return 0;
}