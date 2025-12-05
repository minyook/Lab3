#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5       // 버퍼의 크기 (최대 저장 개수)
#define NUM_PRODUCERS 2     // 생산자 쓰레드 수
#define NUM_CONSUMERS 2     // 소비자 쓰레드 수
#define ITEMS_PER_THREAD 10 // 각 쓰레드가 처리할 데이터 개수

// 공유 자원 (제한 버퍼 및 상태 변수)
int buffer[BUFFER_SIZE];
int in = 0;     // 데이터를 넣을 인덱스 (Producer용)
int out = 0;    // 데이터를 뺄 인덱스 (Consumer용)
int count = 0;  // 현재 버퍼에 저장된 데이터 개수

// 동기화를 위한 도구들
pthread_mutex_t mutex;
pthread_cond_t not_full;  // 버퍼가 꽉 차지 않았음을 알림 (생산자 대기용)
pthread_cond_t not_empty; // 버퍼가 비어있지 않음을 알림 (소비자 대기용)

// 생산자 함수
void *producer(void *arg) {
    long id = (long)arg;
    
    for (int i = 0; i < ITEMS_PER_THREAD; i++) {
        int item = (rand() % 100) + 1; // 1~100 사이 랜덤 데이터 생성
        
        // 1. 임계 구역 진입 (잠금)
        pthread_mutex_lock(&mutex);

        // 2. 버퍼가 꽉 찼는지 확인
        // 주의: if가 아닌 while을 써야 함 (Spurious Wakeup 및 다중 쓰레드 경쟁 대비)
        while (count == BUFFER_SIZE) {
            printf("[생산자 %ld] 버퍼 꽉 참. 대기 중...\n", id);
            pthread_cond_wait(&not_full, &mutex);
        }

        // 3. 데이터 삽입 (Circular Buffer 로직)
        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        count++;
        printf("[생산자 %ld] 데이터 %d 생산 (현재 개수: %d)\n", id, item, count);

        // 4. 대기 중인 소비자 깨우기 & 잠금 해제
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&mutex);

        // 생산 속도 조절을 위한 랜덤 대기
        usleep(rand() % 100000); 
    }
    return NULL;
}

// 소비자 함수
void *consumer(void *arg) {
    long id = (long)arg;

    for (int i = 0; i < ITEMS_PER_THREAD; i++) {
        // 1. 임계 구역 진입 (잠금)
        pthread_mutex_lock(&mutex);

        // 2. 버퍼가 비었는지 확인
        while (count == 0) {
            printf("\t\t[소비자 %ld] 버퍼 빔. 대기 중...\n", id);
            pthread_cond_wait(&not_empty, &mutex);
        }

        // 3. 데이터 꺼내기 (Circular Buffer 로직)
        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        count--;
        printf("\t\t[소비자 %ld] 데이터 %d 소비 (현재 개수: %d)\n", id, item, count);

        // 4. 대기 중인 생산자 깨우기 & 잠금 해제
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&mutex);

        // 소비 속도 조절을 위한 랜덤 대기
        usleep(rand() % 150000);
    }
    return NULL;
}

int main() {
    pthread_t prod_threads[NUM_PRODUCERS];
    pthread_t cons_threads[NUM_CONSUMERS];

    // 뮤텍스 및 조건 변수 초기화
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);

    srand(time(NULL)); // 랜덤 시드 설정

    printf("=== 생산자-소비자 문제 (Buffer Size: %d) ===\n", BUFFER_SIZE);

    // 생산자 쓰레드 생성
    for (long i = 0; i < NUM_PRODUCERS; i++) {
        pthread_create(&prod_threads[i], NULL, producer, (void*)i);
    }

    // 소비자 쓰레드 생성
    for (long i = 0; i < NUM_CONSUMERS; i++) {
        pthread_create(&cons_threads[i], NULL, consumer, (void*)i);
    }

    // 모든 쓰레드가 종료될 때까지 대기
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(prod_threads[i], NULL);
    }
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(cons_threads[i], NULL);
    }

    // 자원 해제
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);

    printf("=== 모든 작업 완료 ===\n");

    return 0;
}