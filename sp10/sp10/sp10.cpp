#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <vector>
using namespace std;


struct THread
{
	HANDLE thread;
	DWORD IdThread;
	volatile long float Iterations;
	void info()
	{
		cout << "ID: " << IdThread << endl;
		cout << "Приоритет: " << GetThreadPriority(thread) << endl;
		cout << "Итерации: " << Iterations << endl;
		cout << "---" << endl;
	}
};
//Общий массив
THread threads[3];


DWORD WINAPI Increment()
{
	long increment = 0;
	while (true)
	{
		//increment
		increment++;

		threads[0].Iterations +=0.00001;
	}
}
DWORD WINAPI Fibonacci()
{
	long fibonacci[3] = { 0,1,1 };
	while (true)
	{
		//fibonacci
		fibonacci[2] = fibonacci[0] + fibonacci[1];
		long temp = fibonacci[1];
		fibonacci[1] = fibonacci[2] - fibonacci[0];
		fibonacci[0] = temp;
		threads[1].Iterations += 0.00001;
	}

}
DWORD WINAPI Factorial()
{
	long factorial = 1;
	int num = 2;
	while (true)
	{
		factorial *= ++num;
		threads[2].Iterations += 0.00001;
	}

}
/*
DWORD WINAPI fromBornToDeath(LPVOID ID)
{
	int id = (int)(intptr_t)ID;
	long increment = 0;
	long factorial = 0;
	int num = 1;
	long fibonacci[3] = { 0,1,1 };
	while (true)
	{
		//increment
		increment++;

		//factorial
		
		factorial *= ++num;

		//fibonacci
		fibonacci[2] = fibonacci[0] + fibonacci[1];
		long temp = fibonacci[1];
		fibonacci[1] = fibonacci[2] - fibonacci[0];
		fibonacci[0] = temp;



		threads[id].Iterations += 1;
	}

}
*/
DWORD WINAPI Updater()
{
	while (true)
	{
		for (int i = 0; i < 3; i++)
		{
			threads[i].info();
		}
		cout << "Нажмите '1','2' или '3' чтобы повысить приоритет соответствующего потока до наивысшего.\nl - для запуска нагрузчика и r для возврата к исходным приоритетам" << endl;
		Sleep(1);
		system("cls");
	}
}

DWORD WINAPI Reloader(LPVOID)
{
	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
	int tick = 0;
	long increment = 0;
	long factorial = 0;
	int num = 1;
	long fibonacci[3] = { 0,1,1 };
	while (tick!=3000)
	{
		//increment
		increment++;

		//factorial

		factorial *= ++num;

		//fibonacci
		fibonacci[2] = fibonacci[0] + fibonacci[1];
		long temp = fibonacci[1];
		fibonacci[1] = fibonacci[2] - fibonacci[0];
		fibonacci[0] = temp;
		Sleep(1);
		tick++;
	}
	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
	return 0;
}

int main()
{
	setlocale(0, "rus");

	SECURITY_ATTRIBUTES sa;
	sa.nLength = sizeof(SECURITY_ATTRIBUTES); sa.lpSecurityDescriptor = NULL; sa.bInheritHandle = TRUE;
	HANDLE Thread3 = CreateThread(&sa, 0, (LPTHREAD_START_ROUTINE)Factorial, NULL, 0, &threads[2].IdThread);
	HANDLE Thread2 = CreateThread(&sa, 0, (LPTHREAD_START_ROUTINE)Fibonacci, NULL, 0, &threads[1].IdThread);
	HANDLE Thread1 = CreateThread(&sa, 0, (LPTHREAD_START_ROUTINE)Increment, NULL, 0, &threads[0].IdThread);
	
	threads[0].thread = Thread1;
	threads[1].thread = Thread2;
	threads[2].thread = Thread3;
	
	if (threads[0].thread == NULL || threads[1].thread == NULL|| threads[2].thread == NULL)
	{
		std::cout << "Не получилось создать поток";
	}
	SetThreadPriority(threads[0].thread, -2);
	SetThreadPriority(threads[1].thread, 0);
	SetThreadPriority(threads[2].thread, 2);

	HANDLE reloader_thread;

	DWORD idThread2;
	HANDLE Update = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Updater, NULL, 0, &idThread2);

	
	do
	{
		switch (_getch())
		{
		case '1':
		{
			SetThreadPriority(threads[0].thread, 2);
			break;
		}
		case '2':
		{
			SetThreadPriority(threads[1].thread, 2);
			break;
		}
		case '3':
		{
			SetThreadPriority(threads[2].thread, 2);
			break;
		}
		case 'r':
		{
			SetThreadPriority(threads[0].thread, -2);
			SetThreadPriority(threads[1].thread, 0);
			SetThreadPriority(threads[2].thread, 2);
			break;
		}
		case 'l':
		{
			DWORD id;
			reloader_thread = CreateThread(NULL, 0, Reloader, NULL, 0, &id);
			break;
		}
		}

	} while (_getch() != 'e');
	
	
	return 0;
}