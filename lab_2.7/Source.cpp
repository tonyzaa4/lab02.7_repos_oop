#include "Money.h"
#include <iostream>

using namespace std;

// Демонстрація розміру для звіту (вимога з методички)
struct DummyPack { LongLong h; unsigned char k; };

#pragma pack(push, 1)
struct DummyPack1 { LongLong h; unsigned char k; };
#pragma pack(pop)

int main() {
    cout << "Розмір класу БЕЗ #pragma pack(1): " << sizeof(DummyPack) << " bytes" << endl;
    cout << "Розмір класу З #pragma pack(1): " << sizeof(DummyPack1) << " bytes\n" << endl;

    Money m1, m2;
    cout << "--- Initialize Money 1 ---" << endl;
    cin >> m1;  // Виклик перевантаженого оператора >>

    cout << "\n--- Initialize Money 2 ---" << endl;
    cin >> m2;

    cout << "\n--- Арифметичні операції ---" << endl;
    cout << "Addition (m1 + m2): " << m1 + m2 << endl;
    cout << "Subtraction (m1 - m2): " << m1 - m2 << endl;

    // Демонстрація двох РІЗНИХ ділень
    cout << "Division 1 (Сума / Суму): " << m1 / m2 << " (коефіцієнт)" << endl;
    cout << "Division 2 (Сума / 2.0): " << m1 / 2.0 << " (нова сума)" << endl;

    cout << "Multiplication (m1 * 1.5): " << m1 * 1.5 << endl;

    cout << "\n--- 6 Операцій порівняння ---" << endl;
    cout << boolalpha; // Вмикаємо вивід true/false замість 1/0
    cout << "m1 == m2 : " << (m1 == m2) << endl;
    cout << "m1 != m2 : " << (m1 != m2) << endl;
    cout << "m1 >  m2 : " << (m1 > m2) << endl;
    cout << "m1 <  m2 : " << (m1 < m2) << endl;
    cout << "m1 >= m2 : " << (m1 >= m2) << endl;
    cout << "m1 <= m2 : " << (m1 <= m2) << endl;

    cout << "\n--- Інкремент та Декремент ---" << endl;
    cout << "m1 початкове: " << m1 << endl;
    cout << "m1++ (постфікс): " << m1++ << " (після цього стало: " << m1 << ")" << endl;
    cout << "++m1 (префікс): " << ++m1 << endl;

    cout << "\n--- Масив об'єктів ---" << endl;
    Money arr[2];
    arr[0] = m1; // Виклик operator=
    arr[1] = m2;
    for (int i = 0; i < 2; i++) {
        cout << "Element " << i + 1 << ": " << arr[i] << endl;
    }

    return 0;
}