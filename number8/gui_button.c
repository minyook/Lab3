#include <gtk/gtk.h>

// 전역 변수로 카운트 관리
int count = 0;
GtkWidget *label;

// 버튼이 클릭되었을 때 실행될 함수
void on_button_clicked(GtkWidget *widget, gpointer data) {
    char buffer[50];
    count++;
    
    // 문자열 포맷팅 후 라벨에 설정
    sprintf(buffer, "현재 클릭 횟수: %d", count);
    gtk_label_set_text(GTK_LABEL(label), buffer);
    
    // 터미널에도 출력
    g_print("Button clicked %d times\n", count);
}

int main(int argc, char *argv[]) {
    GtkWidget *window;
    GtkWidget *button;
    GtkWidget *box; // 위젯을 담을 컨테이너

    gtk_init(&argc, &argv);

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "클릭 카운터");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 200);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // 수직 박스 생성 (위젯을 세로로 5픽셀 간격으로 배치)
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(window), box);

    // 라벨 생성 및 박스에 추가
    label = gtk_label_new("버튼을 눌러보세요!");
    gtk_box_pack_start(GTK_BOX(box), label, TRUE, TRUE, 0);

    // 버튼 생성 및 박스에 추가
    button = gtk_button_new_with_label("클릭하세요");
    g_signal_connect(button, "clicked", G_CALLBACK(on_button_clicked), NULL);
    gtk_box_pack_start(GTK_BOX(box), button, FALSE, FALSE, 10);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}