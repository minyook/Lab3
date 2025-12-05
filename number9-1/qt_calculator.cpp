#include <QApplication>
#include <QWidget>
#include <QGridLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QStringList> // 문자열 쪼개기용

class Calculator : public QWidget {
    QLineEdit *display;

public:
    Calculator(QWidget *parent = nullptr) : QWidget(parent) {
        // 1. 레이아웃 및 화면 설정
        QGridLayout *grid = new QGridLayout(this);
        display = new QLineEdit("");
        display->setAlignment(Qt::AlignRight);
        display->setReadOnly(true); // 입력 불가 (버튼으로만)
        grid->addWidget(display, 0, 0, 1, 4);

        // 2. 버튼 배치
        const char *btnLabels[4][4] = {
            {"7", "8", "9", "/"},
            {"4", "5", "6", "*"},
            {"1", "2", "3", "-"},
            {"C", "0", "=", "+"}
        };

        for (int row = 0; row < 4; ++row) {
            for (int col = 0; col < 4; ++col) {
                QPushButton *btn = new QPushButton(btnLabels[row][col]);
                btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
                grid->addWidget(btn, row + 1, col);

                // 버튼 클릭 시그널 연결
                connect(btn, &QPushButton::clicked, [this, btn]() {
                    handleButton(btn->text());
                });
            }
        }
        setWindowTitle("QT 계산기");
        resize(250, 300);
    }

    void handleButton(QString text) {
        QString currentText = display->text();

        // 1. 초기화 (C)
        if (text == "C") {
            display->clear();
        }
        // 2. 결과 계산 (=)
        else if (text == "=") {
            calculateResult(currentText);
        }
        // 3. 그 외 숫자나 연산자 (+, -, *, /, 0~9)
        else {
            // 그냥 화면에 글자를 계속 이어 붙임 (예: "5" -> "5+" -> "5+5")
            display->setText(currentText + text);
        }
    }

    // 실제 계산을 담당하는 함수 (문자열 파싱)
    void calculateResult(QString text) {
        // 간단한 구현을 위해 사칙연산 기호를 찾음
        char op = 0;
        if (text.contains("+")) op = '+';
        else if (text.contains("-")) op = '-';
        else if (text.contains("*")) op = '*';
        else if (text.contains("/")) op = '/';

        if (op == 0) return; // 연산자가 없으면 무시

        // 연산자 기준으로 문자열을 쪼갬 (예: "5+10" -> "5", "10")
        QStringList parts = text.split(op);
        if (parts.length() != 2) return; // 숫자가 2개가 아니면 에러

        double num1 = parts[0].toDouble();
        double num2 = parts[1].toDouble();
        double result = 0;

        switch(op) {
            case '+': result = num1 + num2; break;
            case '-': result = num1 - num2; break;
            case '*': result = num1 * num2; break;
            case '/': 
                if(num2 != 0) result = num1 / num2; 
                else { display->setText("Error"); return; }
                break;
        }

        // 결과를 화면에 보여줌
        display->setText(QString::number(result));
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    Calculator calc;
    calc.show();
    return app.exec();
}