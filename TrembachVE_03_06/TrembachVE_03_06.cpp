// TrembachVE_03_06.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <windows.h>
using namespace std;

int main()
{
	setlocale(NULL, "Russian");

	const char* eventNames[3] = { "Event_1", "Event_2", "Event_3" };
	HANDLE events[3];

	cout << "Основной процесс запущен. Ожидание событий (10 сек.)" << endl;

	for (int i = 0; i < 3; i++)
	{
		events[i] = CreateEventA(NULL, FALSE, FALSE, eventNames[i]);
		if (events[i] == NULL)
		{
			cout << "Ошибка создания события " << i + 1 << endl;
			return 1;
		}
	}
	DWORD result = WaitForMultipleObjects(3, events, FALSE, 10000);

	if (result == WAIT_TIMEOUT)
	{
		cout << "Истекло время ожидания (10 сек.). Ни одно событие не произошло." << endl;
	}
	else if (result >= WAIT_OBJECT_0 && result < WAIT_OBJECT_0 + 3)
	{
		int eventIndex = result - WAIT_OBJECT_0;
		cout << "Сработало событие №" << eventIndex + 1 << " (" << eventNames[eventIndex] << ")!" << endl;
	}
	else
	{
		cout << "Ошибка при ожидании событий." << endl;
		return 1;
	}

	for (int i = 0; i < 3; i++)
	{
		CloseHandle(events[i]);
	}

	return 0;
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
