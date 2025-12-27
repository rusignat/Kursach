#include <iostream>
#include <Windows.h>
#include <cstdlib>
#include "Header.h"


int digit = 0, startY = 7, startY1 = 20, startX = 10;

void MenuLab3(int num) {
	if (num == 1) {
		std::cout << "Выберите вид вывода заполнения массива:\n"
			<< "1) Змейкой\n"
			<< "2) Спиралью\n";
	}
	else if (num == 2) {
		std::cout << "\nЗадание №2: Получение новой матрицы при помощи переставления её блоков\n"
			<< "1) Смена блоков по часовой\n"
			<< "2) Смена блоков по диагонали\n"
			<< "3) Смена блоков по строкам\n"
			<< "4) Смена блоков по столбцам\n";
	}
	else if (num == 3) {
		std::cout << "Заново запустить это задание?\n"
			<< "1) Да\n"
			<< "2) Нет\n";
	}
	else if (num == 4) {
		std::cout << "\nЗадание №4: Изменение элементов с числом введенным пользователем\n"
			<< "1) Вычесть\n"
			<< "2) Сложить\n"
			<< "3) Умножить\n"
			<< "4) Поделить\n";
	}
	else if (num == 5) {
		std::cout << "Закрыть программу?(При выборе <нет> программа пойдет заново!)\n"
			<< "1) Да\n"
			<< "2) Нет\n";
	}
	else if (num == 6) {
		std::cout << "Задание ИДЗ: Определить и вывести индексы всех седловых точек матрицы:\n"
			<< "Выберите какую матрицу использовать:\n"
			<< "1) Только что созданную.\n"
			<< "2) Матрица, которая задана в программе.\n";
	}
	std::cout << "Выбор: ";


}

void SpiralOrSneak(int& x, int& y, int& minX, int& minY, int num, int N) {
	if (num == 2) {
		if (y == minY + startY && x < (N - 1) * digit - minX)
			x += digit;
		else if (x == (N - 1) * digit - minX && y < (N - 1) * 2 - minY + startY)
			y += 2;
		else if (y == (N - 1) * 2 - minY + startY && x > minX)
			x -= digit;
		else if (x == minX - digit && y > minY + startY)
			y -= 2;
		if (x == minX && y == (N - 1) * 2 - minY + startY) {
			minX += digit;
			minY += 2;
		}
	}
	else {
		if (y < (N - 1) * 2 + startY && x == minX)
			y += 2;
		else if (y == (N - 1) * 2 + startY && x == minX)
			x += digit;
		else if (x > minX && y > startY)
			y -= 2;
		else if (y == startY && x > minX) {
			x += digit;
			minX += 2 * digit;
		}
	}
}
//создание матрицы
void CreatMatrix(int* arr, int choiceOutput, int N) {

	HANDLE console;
	COORD coordConsole;
	console = GetStdHandle(STD_OUTPUT_HANDLE);

	int x = 0, y = startY, min1 = 0, min2 = 0, count = 0;

	for (int* p = arr; p < arr + (N * N); p++) {
		coordConsole.X = x;
		coordConsole.Y = y;
		SetConsoleCursorPosition(console, coordConsole);
		int z = rand() % (N * N);
		*(p + N * ((y - startY) / 2) + (x / digit) - count) = z;
		std::cout << z;
		std::cout.flush();
		Sleep(50);
		SpiralOrSneak(x, y, min1, min2, choiceOutput, N);
		count++;
	}

}

void C(int& x, int& y, int& count) {
	if (x == startX + count && y == startY1 + count) {
		count += 1;
	}


}


void CreAt(int* arr, int N) {
	HANDLE console;
	COORD coordConsole;
	console = GetStdHandle(STD_OUTPUT_HANDLE);

	int x = startX, y = startY1;

	for (int i = 0; i < N - 1; i++) {
		int count = 0;
		for (int* p = arr; p < arr + (N * N); p++) {

			coordConsole.X = x;
			coordConsole.Y = y;
			SetConsoleCursorPosition(console, coordConsole);
			*p = rand() % (N * N);
			std::cout << *p;
			if (count < i) {

			}
		}
	}
}

void SwapElement(int* arr, int N, int num, int num1 = 0) {
	int count = 0;
	bool f = true;
	for (int* t = arr; t < arr + (N * N) / 2; t++) {
		if (count < N / 2 && f) {
			std::swap(*t, *(t + num));
			count++;
		}
		else if (count > 0) {
			if (num1 != 0)
				std::swap(*t, *(t + num1));
			count--;
		}
		if (count == 0 && !f) {
			f = true;
		}
		if (count == N / 2 && f) {
			f = false;
		}
	}
}

void SwapElemColumn(int* arr, int N) {
	int count = 0;
	for (int* t = arr; t + N / 2 + count < arr + (N * N); t++) {
		if ((t - arr) % (N / 2) == 0 && (t - arr) != 0) {
			count += N / 2;
		}
		std::swap(*(t + count), *(t + N / 2 + count));
	}
}

void InsertionSort(int* arr, int N) {
	for (int* p = (arr + 1); p < arr + (N * N); p++) {
		int addNum = *p;
		int* j = p - 1;
		while (j >= arr && *j > addNum) {
			std::swap(*j, *(j + 1));
			--j;
		}
	}
}

void PrintMatrix(int* arr, int N) {
	for (int* p = arr; p < arr + (N * N); p++) {
		std::cout << *p;
		if (*p / 10 == 0)
			std::cout << "  ";
		else
			std::cout << " ";
		if ((p - arr + 1) % N == 0)
			std::cout << "\n\n";
		std::cout.flush();
		Sleep(50);
	}
}

void ArifmAction(int* arr, int N, int num, int numUser) {
	for (int* p = arr; p < arr + (N * N); p++) {
		if (num == 1)
			*p -= numUser;
		if (num == 2)
			*p += numUser;
		if (num == 3)
			*p *= numUser;
		if (num == 4)
			*p /= numUser;
	}
}

int Idz(int* arr, int N, int* t) {
	bool numMax = true, numMin = true;
	int b = ((char*)t - (char*)arr) / 4;
	int a = b / N;
	for (int* p = arr + N * a; p < arr + N * a + N; p++) {
		if (*t < *p) {
			numMax = false;
		}
		if (*t > *p) {
			numMin = false;
		}
	}
	if (numMax || numMin) {
		for (int* p = arr + abs(b - N * a); p < (arr + N * N); p += N) {
			if (numMax && *t > *p)
				numMax = false;
			if (numMin && *t < *p)
				numMin = false;
		}
	}
	if (!numMax && !numMin)
		return false;
	else
		return true;
}

void Iidz(int* arr, int N) {
	int count = 0;
	for (int* p = arr; p < arr + N * N; p++) {
		if (Idz(arr, N, p)) {
			int b = ((char*)p - (char*)arr) / 4;
			int a = b / N;
			count += 1;
			std::cout << "Число найдено под индексом " << b << " в " << b / N + 1 << " строке, в столбце " << abs(b - N * a) + 1 << " и это число = " << *p << "\n";
		}
	}
	if (count == 0)
		std::cout << "\nВ созданной матрице, к сожалению, таких чисел нету в матрице.\n";
}

void BinarySearchNumTask5Task6(int* arr, int N, int num) {
	int left = 0, right = N * N - 1, mid = 0;
	bool checkMid = false;
	while (left <= right) {
		mid = (left + right) / 2;
		if (num < *(arr + mid))
			right = mid - 1;
		else if (num > *(arr + mid))
			left = mid + 1;
		else {
			checkMid = true;
			break;
		}

	}
	if (checkMid) {
		std::cout << "Да есть это число в матрице";
	}
	else {
		std::cout << "Нет нету";
	}
}

int mainLab3() {
	setlocale(0, "");
	srand(time(NULL));
	int N = 0;
	bool Exit = false;
	while (!Exit) {
		int choiceOutputArr = 0, choiceChangeBlocks = 0, choiceExitChBl = 0, choiceArifmeticAction = 0, choiceCreatOrQuest = 0, choiceExit = 0;
		std::cout << "\t\t\t\tПрактическая работа №3\n"
			<< "Задание №1: Создание и вывод массива при помощи указательной арифметики в виде змейки и спирали\n"
			<< "Введите размер квадратной матрицы (размер должен быть четным и больше 2 (Пример: 4, 6...)): ";
		std::cin >> N;
		while (N % 2 != 0) {
			startY += 1;
			std::cout << "Введите размер квадратной матрицы (размер должен быть четным(2, 4, 6...)): ";
			std::cin >> N;
		}
		int* arr = new int[N * N];
		int* arrCopy = new int[N * N];
		digit = sqrt(N) + 1;

		MenuLab3(1);
		std::cin >> choiceOutputArr;
		while (choiceOutputArr < 1 || choiceOutputArr > 2) {
			MenuLab3(1);
			startY += 4;
			std::cin >> choiceOutputArr;
		}

		CreatMatrix(arr, choiceOutputArr, N);
		int downShift = (choiceOutputArr == 1 ? 2 : 1);
		for (int i = 0; i < N * downShift; i++) {
			std::cout << "\n";
		}
		for (int i = 0; i < N * N; i++) {
			arrCopy[i] = arr[i];
		}



		int arrQuest[25] = { 1, 3, 4, 2, 1, 1, 3, 5, 1, 3, 2, 3, 5, 4, 3, 2, 3, 5, 2, 3, 3, 1, 5, 0, 4 };
		int exitNumberTwo = 0;
		while (exitNumberTwo != 2) {
			MenuLab3(6);
			std::cin >> choiceCreatOrQuest;
			while (choiceCreatOrQuest < 1 || choiceCreatOrQuest > 2) {
				MenuLab3(6);
				std::cin >> choiceCreatOrQuest;
			}
			if (choiceCreatOrQuest == 1)
				Iidz(arr, N);
			else {
				PrintMatrix(arrQuest, 5);
				Iidz(arrQuest, 5);
			}
			MenuLab3(3);
			std::cin >> exitNumberTwo;
			while (exitNumberTwo < 1 || exitNumberTwo > 2) {
				MenuLab3(3);
				std::cin >> exitNumberTwo;
			}
		}
		//Задание 2
		while (choiceExitChBl != 2) {
			MenuLab3(2);
			std::cin >> choiceChangeBlocks;
			while (choiceChangeBlocks < 1 || choiceChangeBlocks > 4) {
				MenuLab3(2);
				std::cin >> choiceChangeBlocks;
			}
			switch (choiceChangeBlocks) {
			case(1): {
				SwapElemColumn(arrCopy, N);
				SwapElement(arrCopy, N, ((N * N + N) / 2));
				break;
			}
			case(2): {
				SwapElement(arrCopy, N, ((N * N + N) / 2), ((N / 2 - 1) * N + (N / 2)));
				break;
			}
			case(3): {
				SwapElement(arrCopy, N, (N * N) / 2, (N * N) / 2);
				break;
			}
			case(4): {
				SwapElemColumn(arrCopy, N);
				break;
			}
			}
			PrintMatrix(arrCopy, N);
			MenuLab3(3);
			std::cin >> choiceExitChBl;
			while (choiceExitChBl < 1 || choiceExitChBl > 2) {
				MenuLab3(3);
				std::cin >> choiceExitChBl;
			}
		}
		std::cout << "\nЗадание №3: Сортировка матрицы при помощи Insertion sort с указательной арифметикой\n";
		std::cout << "\nНе отсортированная матрица:\n";
		PrintMatrix(arr, N);
		std::cout << "Отсортированная матрица:\n";
		InsertionSort(arrCopy, N);
		PrintMatrix(arrCopy, N);
		system("pause");
		MenuLab3(4);
		int numberUser = 0;
		std::cin >> choiceArifmeticAction;
		while (choiceArifmeticAction < 1 || choiceArifmeticAction > 4) {
			MenuLab3(4);
			std::cin >> choiceArifmeticAction;
		}
		std::cout << "Введите число: ";
		std::cin >> numberUser;
		std::cout << "\nНе измененная матрица:\n";
		PrintMatrix(arr, N);
		std::cout << "Измененная матрица:\n";
		ArifmAction(arr, N, choiceArifmeticAction, numberUser);
		PrintMatrix(arr, N);


		int D = 0;
		std::cin >> D;
		BinarySearchNumTask5Task6(arrCopy, N, D);

		// удаление динамических массивов
		delete[] arr;
		delete[] arrCopy;

		MenuLab3(5);
		std::cin >> choiceExit;
		while (choiceExit < 1 || choiceExit > 2) {
			MenuLab3(5);
			std::cin >> choiceExit;
		}
		Exit = (choiceExit == 1 ? true : false);
		if (!Exit)
			system("cls");

	}
	std::cout << "\n";
	return 0;
}

