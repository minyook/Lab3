#include <gtk/gtk.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

GtkWidget *entry;

// 버튼 클릭 핸들러
void on_button_clicked(GtkWidget *widget, gpointer data) {
    const char *btn_text = gtk_button_get_label(GTK_BUTTON(widget));
    const char *current_text = gtk_entry_get_text(GTK_ENTRY(entry));
    char buffer[256]; // 텍스트 처리를 위한 버퍼

    // 1. 초기화 (C)
    if (strcmp(btn_text, "C") == 0) {
        gtk_entry_set_text(GTK_ENTRY(entry), "");
    }
    // 2. 결과 계산 (=)
    else if (strcmp(btn_text, "=") == 0) {
        double num1, num2;
        char op;
        double result = 0;

        // sscanf를 사용하여 "숫자 연산자 숫자" 형식을 읽어냅니다.
        // 예: "5.5+10" -> num1=5.5, op='+', num2=10
        // 반환값이 3이면 (변수 3개를 성공적으로 읽었으면) 계산 진행
        if (sscanf(current_text, "%lf%c%lf", &num1, &op, &num2) == 3) {
            switch(op) {
                case '+': result = num1 + num2; break;
                case '-': result = num1 - num2; break;
                case '*': result = num1 * num2; break;
                case '/': 
                    if(num2 != 0) result = num1 / num2; 
                    else result = 0; // 0으로 나누기 방지
                    break;
                default: return; // 알 수 없는 연산자
            }
            
            // 결과 출력 (%g는 소수점 뒤 불필요한 0 제거)
            sprintf(buffer, "%g", result);
            gtk_entry_set_text(GTK_ENTRY(entry), buffer);
        } else {
            // 형식이 맞지 않거나 숫자가 부족한 경우
            gtk_entry_set_text(GTK_ENTRY(entry), "Error");
        }
    }
    // 3. 숫자 및 연산자 입력 (+, -, *, /, 0~9)
    else {
        // 기존 텍스트 뒤에 버튼 글자를 이어 붙임 (String Concatenation)
        // 예: "5" -> "5+" -> "5+5"
        sprintf(buffer, "%s%s", current_text, btn_text);
        gtk_entry_set_text(GTK_ENTRY(entry), buffer);
    }
}

int main(int argc, char *argv[]) {
    GtkWidget *window, *grid, *button;
    
    // 버튼 배치용 배열
    const char *buttons[] = {
        "7", "8", "9", "/",
        "4", "5", "6", "*",
        "1", "2", "3", "-",
        "C", "0", "=", "+"
    };

    gtk_init(&argc, &argv);

    // 윈도우 설정
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "GTK 계산기");
    gtk_window_set_default_size(GTK_WINDOW(window), 250, 300);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    gtk_container_set_border_width(GTK_CONTAINER(window), 10);

    // 그리드 레이아웃
    grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 5);
    gtk_container_add(GTK_CONTAINER(window), grid);

    // 입력창 설정
    entry = gtk_entry_new();
    gtk_grid_attach(GTK_GRID(grid), entry, 0, 0, 4, 1);

    // 버튼 생성 및 배치 루프
    for (int i = 0; i < 16; i++) {
        button = gtk_button_new_with_label(buttons[i]);
        g_signal_connect(button, "clicked", G_CALLBACK(on_button_clicked), NULL);
        
        // 버튼 크기 확장
        gtk_widget_set_hexpand(button, TRUE);
        gtk_widget_set_vexpand(button, TRUE);
        
        int x = i % 4;
        int y = (i / 4) + 1;
        gtk_grid_attach(GTK_GRID(grid), button, x, y, 1, 1);
    }

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}