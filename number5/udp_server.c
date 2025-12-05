#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 30
int main() {
    int serv_sock;
    char message[BUF_SIZE];
    int str_len;
    struct sockaddr_in serv_adr, clnt_adr;
    socklen_t clnt_adr_sz;

    serv_sock = socket(PF_INET, SOCK_DGRAM, 0); // SOCK_DGRAM (UDP)

    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family = AF_INET;
    serv_adr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_adr.sin_port = htons(9001);

    bind(serv_sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr));

    printf("UDP Server waiting...\n");

    while(1) {
        clnt_adr_sz = sizeof(clnt_adr);
        // recvfrom: 데이터와 함께 보낸 사람의 주소도 같이 받음
        str_len = recvfrom(serv_sock, message, BUF_SIZE, 0, 
                           (struct sockaddr*)&clnt_adr, &clnt_adr_sz);
        
        message[str_len] = 0;
        printf("Received: %s\n", message);
        
        // sendto: 받은 주소로 다시 전송
        sendto(serv_sock, message, str_len, 0, 
               (struct sockaddr*)&clnt_adr, clnt_adr_sz);
    }
    close(serv_sock);
    return 0;
}