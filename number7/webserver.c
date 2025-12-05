#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h> // [수정 1] wait 함수를 위해 추가

#define BUF_SIZE 4096
#define PORT 8080

void handle_request(int client_sock);
void send_error(int client_sock);
void execute_cgi(int client_sock, char *path, char *method, char *query_string, char *body);

int main() {
    int serv_sock, clnt_sock;
    struct sockaddr_in serv_adr, clnt_adr;
    socklen_t clnt_adr_sz;

    serv_sock = socket(PF_INET, SOCK_STREAM, 0);
    
    int opt = 1;
    setsockopt(serv_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family = AF_INET;
    serv_adr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_adr.sin_port = htons(PORT);

    if (bind(serv_sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr)) == -1) {
        perror("bind() error"); return 1;
    }
    if (listen(serv_sock, 5) == -1) {
        perror("listen() error"); return 1;
    }

    printf("WebServer is running on port %d...\n", PORT);

    while (1) {
        clnt_adr_sz = sizeof(clnt_adr);
        clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_adr, &clnt_adr_sz);
        
        if (fork() == 0) {
            close(serv_sock);
            handle_request(clnt_sock);
            close(clnt_sock);
            exit(0);
        }
        close(clnt_sock);
    }
    return 0;
}

void handle_request(int client_sock) {
    char buf[BUF_SIZE];
    char method[10];
    char path[100];
    char protocol[10];
    char *body = NULL;
    int str_len;

    str_len = read(client_sock, buf, BUF_SIZE - 1);
    if (str_len <= 0) return;
    buf[str_len] = 0;

    sscanf(buf, "%s %s %s", method, path, protocol);

    if (strcmp(path, "/") == 0) strcpy(path, "/index.html");

    // [수정 2] local_path 크기를 200으로 늘림 (오버플로우 방지)
    char local_path[200];
    sprintf(local_path, ".%s", path);

    if (strstr(path, ".py") != NULL) {
        body = strstr(buf, "\r\n\r\n");
        if (body != NULL) body += 4;
        
        execute_cgi(client_sock, local_path, method, NULL, body);
    } 
    else {
        FILE *fp = fopen(local_path, "rb");
        if (fp == NULL) {
            send_error(client_sock);
            return;
        }

        char header[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
        write(client_sock, header, strlen(header));

        while ((str_len = fread(buf, 1, BUF_SIZE, fp)) > 0) {
            write(client_sock, buf, str_len);
        }
        fclose(fp);
    }
}

void execute_cgi(int client_sock, char *path, char *method, char *query_string, char *body) {
    int input_pipe[2];

    pipe(input_pipe);
    pid_t pid = fork();

    if (pid == 0) { 
        setenv("REQUEST_METHOD", method, 1);
        if (body != NULL) {
            char len_str[20];
            sprintf(len_str, "%ld", strlen(body)); // %d -> %ld (strlen 반환형 맞춤)
            setenv("CONTENT_LENGTH", len_str, 1);
        }

        dup2(input_pipe[0], STDIN_FILENO);
        dup2(client_sock, STDOUT_FILENO);
        
        close(input_pipe[0]);
        close(input_pipe[1]);

        printf("HTTP/1.1 200 OK\r\n");
        execlp("python3", "python3", path, NULL);
        exit(0);

    } else { 
        close(input_pipe[0]);

        if (strcasecmp(method, "POST") == 0 && body != NULL) {
            write(input_pipe[1], body, strlen(body));
        }
        
        close(input_pipe[1]);
        wait(NULL); 
    }
}

void send_error(int client_sock) {
    char msg[] = "HTTP/1.1 404 Not Found\r\nContent-Type: text/plain\r\n\r\n404 Not Found";
    write(client_sock, msg, strlen(msg));
}