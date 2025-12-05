#include <gtk/gtk.h>

// 메인 함수
int main(int argc, char *argv[]) {
    GtkWidget *window;

    // 1. GTK 초기화 (필수)
    gtk_init(&argc, &argv);

    // 2. 윈도우 생성
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "첫 번째 GUI 프로그램");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 300); // 가로 400, 세로 300

    // 3. 'destroy' 시그널 연결 (창 닫기 버튼 누르면 gtk_main_quit 실행)
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // 4. 생성한 위젯들을 화면에 표시
    gtk_widget_show_all(window);

    // 5. 메인 이벤트 루프 실행 (프로그램이 종료되지 않고 대기함)
    gtk_main();

    return 0;
}