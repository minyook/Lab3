#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 30

int main() {
    int sock;
    FILE *fp;
    char buf[BUF_SIZE];
    int read_cnt;
    struct sockaddr_in serv_adr;

    fp = fopen("received.txt", "wb"); // 저장할 파일
    sock = socket(PF_INET, SOCK_STREAM, 0);

    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family = AF_INET;
    serv_adr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_adr.sin_port = htons(9002);

    connect(sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr));

    // 서버가 EOF를 보낼 때까지 계속 읽음
    while((read_cnt = read(sock, buf, BUF_SIZE)) != 0) {
        fwrite((void*)buf, 1, read_cnt, fp);
    }
    
    printf("File received successfully.\n");
    write(sock, "Thank you", 10); // 잘 받았다고 인사

    fclose(fp);
    close(sock);
    return 0;
}