#include <gtk/gtk.h>
#include <stdlib.h>

GtkWidget *entry;  // 입력창
GtkWidget *result_label; // 결과창

// 변환 버튼 콜백 함수
void on_convert(GtkWidget *widget, gpointer data) {
    const char *input_text;
    double celsius, fahrenheit;
    char result_text[100];

    // 1. 입력창에서 텍스트 가져오기
    input_text = gtk_entry_get_text(GTK_ENTRY(entry));
    
    // 2. 문자열을 실수로 변환 (atof) 및 계산
    celsius = atof(input_text);
    fahrenheit = (celsius * 9.0 / 5.0) + 32.0;

    // 3. 결과 문자열 생성 및 라벨 업데이트
    sprintf(result_text, "%.2f °C  ==>  %.2f °F", celsius, fahrenheit);
    gtk_label_set_text(GTK_LABEL(result_label), result_text);
}

int main(int argc, char *argv[]) {
    GtkWidget *window;
    GtkWidget *box;
    GtkWidget *calc_button;

    gtk_init(&argc, &argv);

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "온도 변환기");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 150);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // 박스 레이아웃
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    // 여백 설정 (상하좌우 20픽셀)
    gtk_container_set_border_width(GTK_CONTAINER(window), 20);
    gtk_container_add(GTK_CONTAINER(window), box);

    // 설명 라벨
    GtkWidget *info_label = gtk_label_new("섭씨 온도를 입력하세요:");
    gtk_box_pack_start(GTK_BOX(box), info_label, FALSE, FALSE, 0);

    // 입력창 (Entry)
    entry = gtk_entry_new();
    gtk_box_pack_start(GTK_BOX(box), entry, FALSE, FALSE, 0);

    // 변환 버튼
    calc_button = gtk_button_new_with_label("변환하기");
    g_signal_connect(calc_button, "clicked", G_CALLBACK(on_convert), NULL);
    gtk_box_pack_start(GTK_BOX(box), calc_button, FALSE, FALSE, 0);

    // 결과 표시 라벨
    result_label = gtk_label_new("결과가 여기에 표시됩니다.");
    gtk_box_pack_start(GTK_BOX(box), result_label, TRUE, TRUE, 0);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}