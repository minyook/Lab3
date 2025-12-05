#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int serv_sock, clnt_sock;
    struct sockaddr_in serv_addr, clnt_addr;
    socklen_t clnt_addr_size;
    char message[100];

    // 1. 소켓 생성
    serv_sock = socket(PF_INET, SOCK_STREAM, 0); 

    // 2. 주소 할당 (IP, PORT 설정)
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(9000); // 포트 9000

    bind(serv_sock, (struct sockaddr*) &serv_addr, sizeof(serv_addr));
    
    // 3. 연결 대기 상태
    listen(serv_sock, 5); 

    printf("TCP Server waiting...\n");

    // 4. 연결 수락 (블로킹)
    clnt_addr_size = sizeof(clnt_addr);
    clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_addr, &clnt_addr_size);

    // 5. 데이터 송수신 (Echo)
    while (1) {
        int str_len = read(clnt_sock, message, sizeof(message));
        if (str_len == 0) break; // 클라이언트가 끊으면 종료
        
        write(clnt_sock, message, str_len); // 받은 거 그대로 전송
        write(1, message, str_len); // 서버 화면에도 출력
    }

    close(clnt_sock);
    close(serv_sock);
    return 0;
}