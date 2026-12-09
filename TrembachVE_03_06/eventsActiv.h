#include <iostream>
#include <windows.h>
using namespace std;

int main(int argc, char* argv[])
{
    setlocale(NULL, "Russian");

    if (argc != 2)
    {
        cout << "Использование: eventsActiv.exe <номер события 1-3>" << endl;
        return 1;
    }

    int eventNum = atoi(argv[1]);
    if (eventNum < 1 || eventNum > 3)
    {
        cout << "Номер события должен быть от 1 до 3" << endl;
        return 1;
    }

    const char* eventNames[3] = { "Event_1", "Event_2", "Event_3" };
    const char* targetName = eventNames[eventNum - 1];

    HANDLE hEvent = OpenEventA(EVENT_MODIFY_STATE, FALSE, targetName);

    if (hEvent == NULL)
    {
        cout << "Не удалось найти событие. Убедитесь, что основной процесс запущен!" << endl;
        return 1;
    }

    SetEvent(hEvent);
    cout << "Событие " << eventNum << " (" << targetName << ") активировано!" << endl;

    CloseHandle(hEvent);
    return 0;
}

