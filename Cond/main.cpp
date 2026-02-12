#include <iostream>
#include <thread>
#include <mutex>
#include <Windows.h>
#include <condition_variable>

using namespace std;

mutex mtx;
condition_variable cv;
bool start = false;  // сигнальная переменная

void Wait()
{
    unique_lock<mutex>lock(mtx);
    cout << "Скоро будильник прозвенит..... \n";
    // Классический цикл ожидания
    while (start == false)
    {
        cv.wait(lock); // pause
    }
    // воспроизведение нот
    Beep(261, 100); // До, 300 мс
    Beep(294, 100); // Ре
    Beep(329, 100); // Ми
    Beep(349, 200); // Фа
    Beep(392, 100); // Соль
    Beep(440, 100); // Ля
    Beep(493, 100); // Си
    Beep(523, 500); // До (выше)
}
void Taimer()
{
    {
        lock_guard<mutex> lk(mtx);
        Sleep(3000); // таимер,пауз на 4 секунды
        start = true;
    }
    cv.notify_one(); // пробуждает ожидающий поток(воспроизведение звукового сигнала)
}
int main()
{
    setlocale(0, "ru");

    thread t1(Wait);
    thread t2(Taimer);

    t1.join();
    t2.join();
}