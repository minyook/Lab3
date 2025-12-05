#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 30

int main() {
    int serv_sock, clnt_sock;
    FILE * fp;
    char buf[BUF_SIZE];
    int read_cnt;
    struct sockaddr_in serv_adr, clnt_adr;
    socklen_t clnt_adr_sz;

    fp = fopen("file_sender.c", "rb"); // 자기 자신의 소스코드 파일을 엶
    serv_sock = socket(PF_INET, SOCK_STREAM, 0);
    
    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family = AF_INET;
    serv_adr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_adr.sin_port = htons(9002);

    bind(serv_sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr));
    listen(serv_sock, 5);

    printf("Waiting for file request...\n");
    clnt_adr_sz = sizeof(clnt_adr);
    clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_adr, &clnt_adr_sz);

    // 파일 내용을 읽어서 전송
    while(1) {
        read_cnt = fread((void*)buf, 1, BUF_SIZE, fp);
        if (read_cnt < BUF_SIZE) {
            write(clnt_sock, buf, read_cnt);
            break; // 파일 끝 도달
        }
        write(clnt_sock, buf, BUF_SIZE);
    }
    
    // 소켓의 '출력' 스트림만 닫음 (EOF 전송 효과)
    shutdown(clnt_sock, SHUT_WR); 
    read(clnt_sock, buf, BUF_SIZE); // 클라이언트의 마지막 인사 수신 대기
    printf("File sent successfully.\n");

    fclose(fp);
    close(clnt_sock);
    close(serv_sock);
    return 0;
}