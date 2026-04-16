#include <iostream>
#include <iomanip>
#include <windows.h>
#include <cmath>

using namespace std;

ostream& mytab(ostream& os) {
    os << "\t";
    return os;
}

class Function {
private:
    double* x;
    double* y;
    int size;

public:
    Function(int n = 0) {
        size = n;
        if (size > 0) {
            x = new double[size];
            y = new double[size];
        }
        else {
            x = nullptr;
            y = nullptr;
        }
    }

    ~Function() {
        delete[] x;
        delete[] y;
    }

    void setData(const double xs[], const double ys[], int n) {
        delete[] x;
        delete[] y;
        size = n;
        x = new double[size];
        y = new double[size];
        for (int i = 0; i < size; i++) {
            x[i] = xs[i];
            y[i] = ys[i];
        }
    }

    void drawGraph() const {
        cout << "\nУмовний графік функції:\n";
        for (int i = 0; i < size; i++) {
            cout << "x = " << x[i] << " ";
            int stars = (int)fabs(y[i]);
            for (int j = 0; j < stars; j++) {
                cout << "*";
            }
            cout << " (" << y[i] << ")" << endl;
        }
    }

    void writeFormattedToFile(const char* filename) const {
        FILE* f;
        fopen_s(&f, filename, "w");
        if (!f) {
            cout << "Помилка створення файлу!" << endl;
            return;
        }

        for (int i = 0; i < size; i++) {
            fprintf(f, "%+10.3f\t%+10.3f\n", x[i], y[i]);
        }

        fclose(f);
    }

    friend ostream& operator<<(ostream& os, const Function& f);
    friend void findMinMax(const Function& f);
};

ostream& operator<<(ostream& os, const Function& f) {
    os << "Таблиця значень функції:\n";
    os << "X" << mytab << "Y\n";
    for (int i = 0; i < f.size; i++) {
        os << f.x[i] << mytab << f.y[i] << endl;
    }
    return os;
}

void findMinMax(const Function& f) {
    if (f.size == 0) return;

    double minVal = f.y[0];
    double maxVal = f.y[0];

    for (int i = 1; i < f.size; i++) {
        if (f.y[i] < minVal) minVal = f.y[i];
        if (f.y[i] > maxVal) maxVal = f.y[i];
    }

    cout << "Мінімальне значення: " << minVal << endl;
    cout << "Максимальне значення: " << maxVal << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    double xs[] = { 1, 2, 3, 4, 5 };
    double y1[] = { 2, 4, 6, 8, 10 };
    double y2[] = { 3, 5, 7, 9, 11 };

    Function f1, f2;
    f1.setData(xs, y1, 5);
    f2.setData(xs, y2, 5);

    cout << "Перша функція:\n";
    cout << f1;
    findMinMax(f1);
    f1.drawGraph();
    f1.writeFormattedToFile("output1.txt");

    cout << "\nДруга функція:\n";
    cout << f2;
    findMinMax(f2);
    f2.drawGraph();
    f2.writeFormattedToFile("output2.txt");

    cout << "\nДані записано у файли output1.txt і output2.txt\n";

    return 0;
}