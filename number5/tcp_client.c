#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char message[100];
    int str_len;

    sock = socket(PF_INET, SOCK_STREAM, 0);

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(9000);

    // 1. 서버로 연결 요청
    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1)
        printf("connect() error\n");

    while (1) {
        printf("메시지 입력 (Q to quit): ");
        scanf("%s", message);

        if (strcmp(message, "Q") == 0) break;

        write(sock, message, strlen(message)); // 전송
        str_len = read(sock, message, sizeof(message) - 1); // 수신
        
        message[str_len] = 0;
        printf("서버로부터 온 메시지: %s\n", message);
    }
    close(sock);
    return 0;
}