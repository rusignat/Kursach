#include <iostream>
#include <chrono>
#include <cstdlib>
#include "Header.h"


const int arrLen = 100;
bool checkExit = true, checkPov = false;
int choiceItemMain, choiceItemSort, choiceItemExit;
int arr[arrLen];


void MenuLab2(int menu) {
	switch (menu) {
	case(1): {
		std::cout << "			ГЛАВНОЕ МЕНЮ			" << std::endl
			<< "Пункт 1: Отсортировать массив пятью разными сортировками" << std::endl
			<< "Пункт 2: Поиск min/max в отсортированном и неотсортированном массиве" << std::endl
			<< "Пункт 3: Среднее значение (min/max) и поиск всех индексов чисел = ср. знач." << std::endl
			<< "Пункт 4: Количество элементов массива меньше введенного с клавиатуры числа" << std::endl
			<< "Пункт 5: Количество элементов массива больше введенного с клавиатуры числа" << std::endl
			<< "Пункт 6: Поиск введеного с клавиатуры числа в массиве" << std::endl
			<< "Пункт 7: Смена элементов массива при помощи введенных индексов" << std::endl
			<< "Пункт 8: Д/З Замена каждого элемента на сумму соседних(первый и последний заменить на 0)" << std::endl;
		break;
	}
	case(2): {
		std::cout << "\n\n1: Вернуться в главное меню" << std::endl
			<< "2: Запустить этот же пункт повторно" << std::endl
			<< "3: Закрыть программу" << std::endl;
		break;
	}
	case(3): {
		std::cout << "1: Отсортированный массив" << std::endl
			<< "2: Неотсортированный массив" << std::endl;
		break;
	}
	}
	std::cout << "Выберите пункт: ";
}

void ChoiceMenu() {

	MenuLab2(1);
	std::cin >> choiceItemMain;
	while (choiceItemMain < 1 || choiceItemMain > 9) {
		MenuLab2(1);
		std::cin >> choiceItemMain;
	}

}

void ChoiceMenuExit() {
	MenuLab2(2);
	std::cin >> choiceItemExit;
	while (choiceItemExit < 1 || choiceItemExit > 3) {
		MenuLab2(2);
		std::cin >> choiceItemExit;
	}
	std::cout << std::endl;
	if (choiceItemExit == 1)
		checkPov = false;
	if (choiceItemExit == 2)
		checkPov = true;
	else if (choiceItemExit == 3)
		checkExit = false;

}

void ChoiceMenuSort() {
	MenuLab2(3);
	std::cin >> choiceItemSort;
	while (choiceItemSort < 1 || choiceItemSort > 2) {
		MenuLab2(3);
		std::cin >> choiceItemSort;
	}
}

void PrintArray(int* arr) {
	for (int i = 0; i < arrLen; i++) {
		std::cout << arr[i] << " ";
	}
}

void CreatArray(int* arr) {
	for (int i = 0; i < arrLen; i++) {
		arr[i] = rand() % 199 - 99;
	}
}

void BubbleSort(int* arr) {
	for (int i = 0; i < arrLen - 1; i++) {
		bool checkFlage = true;
		for (int j = 0; j < arrLen - i - 1; j++) {
			if (arr[j] > arr[j + 1]) {
				std::swap(arr[j], arr[j + 1]);
				checkFlage = false;
			}
		}
		if (checkFlage) {
			break;
		}
	}
}

void ShakerSort(int* arr) {
	int left = 0, right = arrLen - 1;
	bool checkFlag = true;
	while (left <= right && checkFlag) {
		checkFlag = false;
		for (int i = left; i < right; i++) {
			if (arr[i] > arr[i + 1]) {
				std::swap(arr[i], arr[i + 1]);
				checkFlag = true;
			}
		}
		--right;

		for (int i = right; i > left; i--) {
			if (arr[i] < arr[i - 1]) {
				std::swap(arr[i], arr[i - 1]);
				checkFlag = true;
			}
		}
		++left;

	}
}

void InsertionSort(int* arr) {
	for (int i = 1; i < arrLen; i++) {
		int addNum = arr[i];
		int j = i - 1;
		while (j >= 0 && arr[j] > addNum) {
			std::swap(arr[j], arr[j + 1]);
			--j;
		}
	}
}

void Merge(int* arr, int left, int mid, int right) {
	int lenArrLeft = mid - left + 1, lenArrRight = right - mid;
	int* arrLeft = new int[lenArrLeft];
	int* arrRight = new int[lenArrRight];

	for (int i = 0; i < lenArrLeft; i++)
		arrLeft[i] = arr[left + i];
	for (int j = 0; j < lenArrRight; j++)
		arrRight[j] = arr[mid + j + 1];

	int l = 0, r = 0, arrIndex = left;
	while (l < lenArrLeft && r < lenArrRight) {
		if (arrLeft[l] <= arrRight[r])
			arr[arrIndex++] = arrLeft[l++];
		else
			arr[arrIndex++] = arrRight[r++];
	}
	while (l < lenArrLeft)
		arr[arrIndex++] = arrLeft[l++];
	while (r < lenArrRight)
		arr[arrIndex++] = arrRight[r++];

	delete[] arrLeft;
	delete[] arrRight;
}

void MergeSort(int* arr, int left, int right) {
	if (left < right) {
		int mid = (left + right) / 2;
		MergeSort(arr, left, mid);
		MergeSort(arr, mid + 1, right);
		Merge(arr, left, mid, right);
	}
}

int MidQuickSort(int* arr, int low, int high) {
	int midIndex = (low + high) / 2;
	if (arr[low] > arr[high])
		std::swap(arr[low], arr[high]);
	if (arr[low] > arr[midIndex])
		std::swap(arr[low], arr[midIndex]);
	if (arr[midIndex] > arr[high])
		std::swap(arr[midIndex], arr[high]);
	return midIndex;
}

void QuickSort(int* arr, int left, int right) {
	int mid = arr[MidQuickSort(arr, left, right)];
	int l = left, r = right;
	while (l < r) {
		while (arr[l] < mid)
			l++;
		while (arr[r] > mid)
			r--;
		if (l <= r) {
			std::swap(arr[l], arr[r]);
			l++;
			r--;
		}
	}
	if (l < right)
		QuickSort(arr, l, right);
	if (r > left)
		QuickSort(arr, left, r);
}

template<typename Func>
void TimeAndStartWorkFuncSimple(Func func, int* arr) {
	auto start = std::chrono::steady_clock::now();
	func(arr);
	auto end = std::chrono::steady_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
	std::cout << "Отсортированный массив: ";
	PrintArray(arr);
	std::cout << "\nВремя работы функции: " << duration.count() << " наносекунд" << std::endl;

}

template<typename Func>
void TimeAndStartWorkFuncEffect(Func func, int* arr) {
	auto start = std::chrono::steady_clock::now();
	func(arr, 0, arrLen - 1);
	auto end = std::chrono::steady_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
	std::cout << "Отсортированный массив: ";
	PrintArray(arr);
	std::cout << "\nВремя работы функции: " << duration.count() << " наносекунд" << std::endl;

}

int SearchMin(int* arr, int check) {
	int min;
	if (check == 0) {
		min = arr[0];
		for (int i = 1; i < arrLen - 1; i++) {
			if (min > arr[i])
				min = arr[i];
		}
		return min;
	}
	else {
		return min = arr[0];
	}
}

int SearchMax(int* arr, int check) {
	int max;
	if (check == 0) {
		max = arr[0];
		for (int i = 1; i < arrLen - 1; i++) {
			if (max < arr[i])
				max = arr[i];
		}
		return max;
	}
	else {
		return max = arr[arrLen - 1];
	}
}

void TimeSearchMinMax(int* arr, int check) {
	auto start = std::chrono::steady_clock::now();
	int min = SearchMin(arr, check), max = SearchMax(arr, check);
	auto end = std::chrono::steady_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
	std::cout << "\nmin: " << min << " max: " << max;
	std::cout << "\nВремя поиска min/max: " << duration.count() << " наносекунд" << std::endl;
}

int BinarySearchIndexTask4(int* arr, int num, int sort) {
	int left = 0, right = arrLen - 1, mid = 0, coli = 0;
	bool checkMid = false;
	auto start = std::chrono::steady_clock::now();
	if (sort == 1) {
		while (left <= right) {
			mid = (left + right) / 2;
			if (num < arr[mid])
				right = mid - 1;
			else if (num > arr[mid])
				left = mid + 1;
			else {
				checkMid = true;
				break;
			}
		}
		if (checkMid) {
			left = mid - 1;
			right = mid + 1;
			while (arr[left] == num)
				left--;
			while (arr[right] == num)
				right++;
			for (int i = left + 1; i < right; i++)
				std::cout << i << " ";
			coli = right - left - 1;
		}

	}
	else {
		for (int i = 0; i < arrLen; i++) {
			if (arr[i] == num) {
				std::cout << i << " ";
				coli += 1;
			}
		}
	}
	auto end = std::chrono::steady_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
	if (coli == 0)
		std::cout << "Нету чисел равных среднему значению max/min.";
	std::cout << "\nВремя поиска: " << duration.count() << " наносекунд";
	return coli;

}

int BinarySearchNumTask5Task6(int* arr, int num, int task) {
	int left = 0, right = arrLen - 1, mid = 0;
	bool checkMid = false;
	while (left <= right) {
		mid = (left + right) / 2;
		if (num < arr[mid])
			right = mid - 1;
		else if (num > arr[mid])
			left = mid + 1;
		else {
			checkMid = true;
			break;
		}
	}
	if (checkMid) {
		if (task == 0) {
			left = mid - 1;
			while (arr[left] == num)
				left--;
			return left + 1;
		}
		else {
			right = mid + 1;
			while (arr[right] == num)
				right++;
			return right - 1;
		}

	}
	else {
		return mid;
	}
}

void BinarySearchNumTask7(int* arr, int num, int sort) {
	auto start = std::chrono::steady_clock::now();
	bool checkNum = false;
	if (sort == 0) {
		for (int i = 0; i < arrLen; i++) {
			if (arr[i] == num) {
				checkNum = true;
				break;
			}
		}
	}
	else {
		int left = 0, right = arrLen - 1, mid = 0;
		while (left <= right) {
			mid = (left + right) / 2;
			if (num < arr[mid])
				right = mid - 1;
			else if (num > arr[mid])
				left = mid + 1;
			else {
				checkNum = true;
				break;
			}
		}
	}
	auto end = std::chrono::steady_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
	if (checkNum)
		std::cout << "Введенное число пользователем, есть в массиве";
	else
		std::cout << "Введенное число пользователем,к сожалению, нет в массиве";
	std::cout << "\nВремя поиска введонного числа пользователем: " << duration.count() << " наносекунд" << std::endl;
}

void SwapElement(int* arr, int index1, int index2) {
	int el = arr[index1];
	arr[index1] = arr[index2];
	arr[index2] = el;
}

void S(int* arr, int* arr1) {
	int mid = (5 - 1) / 2, l = 0, r = 0, count = 0;
	while (-1 < mid - l && mid + r < 5) {
		if (arr[mid - l] * arr[mid - l] > arr[mid + r])
			arr1[count++] = arr[mid + r++] * arr[mid + r++];
		else
			arr1[count++] = arr[mid - l++] * arr[mid - l++];
	}
	while (-1 < mid - l)
		arr1[count++] = arr[mid - l++] * arr[mid - l++];
	while (mid + r < 5)
		arr1[count++] = arr[mid + r++] * arr[mid + r++];
}

int mainLab2() {
	while (checkExit) {
		setlocale(0, "");
		srand(time(NULL));

		if (!checkPov) {
			ChoiceMenu();
		}
		switch (choiceItemMain) {
		case(1): {
			std::cout << "\nЗадание №1: Пять сортировок массива.";
			std::cout << "\nСортировка Bubble Sort: \n";
			std::cout << "Неотсортированный массив: ";
			CreatArray(arr);
			PrintArray(arr);
			std::cout << std::endl;
			TimeAndStartWorkFuncSimple(BubbleSort, arr);

			system("pause");

			std::cout << "\nСортировка Shaker Sort: \n";
			std::cout << "Неотсортированный массив: ";
			CreatArray(arr);
			PrintArray(arr);
			std::cout << std::endl;
			TimeAndStartWorkFuncSimple(ShakerSort, arr);

			system("pause");

			std::cout << "\nСортировка Insertion Sort: \n";
			std::cout << "Неотсортированный массив: ";
			CreatArray(arr);
			PrintArray(arr);
			std::cout << std::endl;
			TimeAndStartWorkFuncSimple(InsertionSort, arr);

			system("pause");

			std::cout << "\nСортировка Merge Sort: \n";
			std::cout << "Неотсортированный массив: ";
			CreatArray(arr);
			PrintArray(arr);
			std::cout << std::endl;
			TimeAndStartWorkFuncEffect(MergeSort, arr);

			system("pause");

			std::cout << "\nСортировка Quick Sort: \n";
			std::cout << "Неотсортированный массив: ";
			CreatArray(arr);
			PrintArray(arr);
			std::cout << std::endl;
			TimeAndStartWorkFuncEffect(QuickSort, arr);
			break;
		}
		case(2): {
			std::cout << "\nЗадание №2: Поиск min/max в отсортированном и неотсортированном массиве."
				<< "\nМассив чисел (неотсортированный):\n";
			CreatArray(arr);
			PrintArray(arr);
			std::cout << "\n\nВ неотсортированном: ";
			TimeSearchMinMax(arr, 0);
			QuickSort(arr, 0, arrLen - 1);
			std::cout << "\nВ отсортированном: ";
			TimeSearchMinMax(arr, 1);
			break;
		}
		case(3): {
			CreatArray(arr);
			int min = SearchMin(arr, 0), max = SearchMax(arr, 0), num = (min + max) / 2;
			int countNo = 0;

			std::cout << "\nЗадание №3: Среднее значение (min/max) и поиск всех индексов чисел = ср. знач."
				<< "\nМаксимальный и минимальный элемент массива: "
				<< "\nmin: " << min << " max: " << max
				<< "\nСреднее значение min/max: " << num;

			std::cout << "\n\nНеотсортированный массив: ";
			PrintArray(arr);

			std::cout << "\n\nИндексы этого числа в неотсортированном массиве: ";
			int count = BinarySearchIndexTask4(arr, num, 0);
			std::cout << "\nКоличество найденных элементов в массиве: " << count;

			QuickSort(arr, 0, arrLen - 1);
			std::cout << "\n\nОтсортированный массив: ";
			PrintArray(arr);

			std::cout << "\n\nИндексы этого числа в отсортированном массиве: ";
			int countSort = BinarySearchIndexTask4(arr, num, 1);
			std::cout << "\nКоличество найденных элементов в массиве: " << countSort;
			break;
		}
		case(4): {
			CreatArray(arr);
			std::cout << "\nЗадание №4: Количество элементов массива меньше введенного с клавиатуры числа."
				<< "\nОтсортированный массив: ";
			QuickSort(arr, 0, arrLen - 1);
			PrintArray(arr);
			int vodNumMore;
			std::cout << "\nВведите число: ";
			std::cin >> vodNumMore;
			int vodNumIndexMore = BinarySearchNumTask5Task6(arr, vodNumMore, 0);
			std::cout << "Количество чисел меньше " << vodNumMore << ": " << vodNumIndexMore;
			break;
		}
		case(5): {
			std::cout << "\nЗадание №5: Количество элементов массива больше введенного с клавиатуры числа.";
			std::cout << "\nОтсортированный массив: ";
			CreatArray(arr);
			QuickSort(arr, 0, arrLen - 1);
			PrintArray(arr);
			int vodNumLess;
			std::cout << "\nВведите число: ";
			std::cin >> vodNumLess;
			int vodNumIndexLess = BinarySearchNumTask5Task6(arr, vodNumLess, 1);
			std::cout << "Количество чисел больше " << vodNumLess << ": " << arrLen - 1 - vodNumIndexLess;
			break;
		}
		case(6): {
			std::cout << "\nЗадание №5: Поиск введеного с клавиатуры числа в массиве.";
			std::cout << "\nНеотсортированный массив: ";
			CreatArray(arr);
			PrintArray(arr);
			int vodNum;
			std::cout << "\nВведите число: ";
			std::cin >> vodNum;
			std::cout << "\nВ неотсортированном массиве:\n";
			BinarySearchNumTask7(arr, vodNum, 0);

			QuickSort(arr, 0, arrLen - 1);
			std::cout << "\nВ oтсортированном массиве:\n";
			BinarySearchNumTask7(arr, vodNum, 1);
			break;
		}
		case(7): {
			std::cout << "\nЗадание №7: Смена элементов массива при помощи введенных индексов.\n";
			CreatArray(arr);
			ChoiceMenuSort();
			if (choiceItemSort == 1)
				QuickSort(arr, 0, arrLen - 1);
			PrintArray(arr);
			int index1 = 0, index2 = 0;
			std::cout << "\nВыведите индексы чисел которые надо поменять (от 0 до 99): ";
			std::cout << "\nПервый индекс: ";
			std::cin >> index1;
			std::cout << "Второй индекс: ";
			std::cin >> index2;
			SwapElement(arr, index1, index2);
			std::cout << "Массив с измененными элементами по индексу:\n";
			PrintArray(arr);
			break;
		}
		case(8): {
			std::cout << "\nЗадание №8: Д/З Замена каждого элемента на сумму соседних(первый и последний заменить на 0).\n";
			CreatArray(arr);
			ChoiceMenuSort();
			if (choiceItemSort == 1)
				QuickSort(arr, 0, arrLen - 1);
			std::cout << "\nИсходный массив: ";
			PrintArray(arr);
			for (int i = 1; i < arrLen - 1; i++) {
				arr[i] = arr[i - 1] + arr[i + 1];
			}
			arr[0] = 0;
			arr[arrLen - 1] = 0;
			std::cout << "\nИзмененный массив:\n";
			PrintArray(arr);
			break;
		}
		case(9): {
			int arr1[5] = { -5, -2, -1, 3, 4 };
			int* arr2 = new int[5];
			//{25, 9, 1, 4, 16}
			S(arr1, arr2);
			PrintArray(arr2);
			delete[] arr2;
		}
		}


		ChoiceMenuExit();
	}

	return 0;
}