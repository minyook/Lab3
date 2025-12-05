#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 30

int main() {
    int sock;
    char message[BUF_SIZE];
    int str_len;
    socklen_t adr_sz;
    struct sockaddr_in serv_adr, from_adr; // from_adr 추가 (누가 보냈는지 받기 위해)

    sock = socket(PF_INET, SOCK_DGRAM, 0);

    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family = AF_INET;
    serv_adr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_adr.sin_port = htons(9001);

    // [변경점] while 문으로 감싸서 계속 실행되게 함
    while(1) {
        printf("메시지 입력 (q to quit): ");
        scanf("%s", message); // 공백 없는 문자열 입력

        if(!strcmp(message, "q") || !strcmp(message, "Q")) 
            break; // q 입력 시 종료

        // 데이터 전송
        sendto(sock, message, strlen(message), 0, 
               (struct sockaddr*)&serv_adr, sizeof(serv_adr));

        // 데이터 수신
        adr_sz = sizeof(from_adr);
        str_len = recvfrom(sock, message, BUF_SIZE, 0, 
                           (struct sockaddr*)&from_adr, &adr_sz);
        
        message[str_len] = 0;
        printf("서버로부터 회신: %s\n", message);
    }

    close(sock);
    return 0;
}