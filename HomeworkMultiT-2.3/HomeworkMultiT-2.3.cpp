// HomeworkMultiT-2.3.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include "Data.h"
#include <iostream>
#include <vector>
#include <Windows.h>
#include <thread> 


void swap(Data& data1, Data& data2)
{
    std::lock(data1.mutex_, data2.mutex_);

    //swap
    int tmp = data1.getValue();
    data1.setValue(data2.getValue());
    data2.setValue(tmp);

    std::cout << std::endl << "ThreadId: " << std::this_thread::get_id() << ". after: " __FUNCTION__ << std::endl;
    std::cout << "value_ = " << data1.getValue() << ";" << std::endl;
    std::cout << "value_ = " << data2.getValue() << ";" << std::endl;

    data1.mutex_.unlock();
    data2.mutex_.unlock();
}

void swapScopedLock(Data& data1, Data& data2)
{
    std::scoped_lock lock(data1.mutex_, data2.mutex_);

    //swap
    int tmp = data1.getValue();
    data1.setValue(data2.getValue());
    data2.setValue(tmp);

    std::cout << std::endl << "ThreadId: " << std::this_thread::get_id() << ". after: " __FUNCTION__ << std::endl;
    std::cout << "value_ = " << data1.getValue() << ";" << std::endl;
    std::cout << "value_ = " << data2.getValue() << ";" << std::endl;
}


void swapUniqueLock(Data& data1, Data& data2)
{
    std::unique_lock<std::mutex> lock1(data1.mutex_, std::defer_lock);
    std::unique_lock<std::mutex> lock2(data2.mutex_, std::defer_lock);
    lock1.lock();
    lock2.lock();
    //swap
    int tmp = data1.getValue();
    data1.setValue(data2.getValue());
    data2.setValue(tmp);

    std::cout << std::endl << "ThreadId: " << std::this_thread::get_id() << ". after: " __FUNCTION__ << std::endl;
    std::cout << "value_ = " << data1.getValue() << ";" << std::endl;
    std::cout << "value_ = " << data2.getValue() << ";" << std::endl;
    lock1.unlock();
    lock2.unlock();
}

int main()
{
    std::cout << "ID main thread: " << std::this_thread::get_id() << "\n";

    Data data1(111);
    Data data2(222);

    std::cout << "\nbefore:\n";
    std::cout << "value_ = " << data1.getValue() << ";" << std::endl;
    std::cout << "value_ = " << data2.getValue() << ";" << std::endl;

    std::thread thread1(swap, std::ref(data1), std::ref(data2));
    std::thread thread2(swapScopedLock, std::ref(data1), std::ref(data2));
    std::thread thread3(swapUniqueLock, std::ref(data1), std::ref(data2));

    thread1.join();
    thread2.join();
    thread3.join();

    std::cout << "\n\nend of main\n";
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
