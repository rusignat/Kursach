#include <iostream>
#include <fstream>
#include <windows.h>
#include "Header.h"

using namespace std;

const int sizeCharArray = 1000;
const int sizeSubStr = 10;
int countSizeChar = 0;


void MenuLab4(int choiceMenu) {
	if (choiceMenu == 1) {
		cout << "         Практическая работа №3       " << endl
			<< "Для начала выберем с каким текстом будем работать." << endl
			<< "1) с текстовым файлом (готовый текст)" << endl
			<< "2) с текстом пользователя (текст введенный клавиатурой)" << endl;
	}
	else if (choiceMenu == 2) {
		cout << "\nТеперь выбирете с помощью какого поиска его найти" << endl
			<< "1) С помощью алгоритма КМП" << endl
			<< "2) С помощью прямого(обычный перебор)" << endl;
	}
	else if (choiceMenu == 3) {
		cout << "\n\nЗапустить программу заново?" << endl
			<< "1) Да" << endl
			<< "2) Нет" << endl;
	}
	cout << "Ваш выбор: ";
}

void PrintCharArray(char* arr) {
	for (int i = 0; i < sizeCharArray; i++) {
		if (arr[i] == '\0') {
			break;
		}
		cout << arr[i];

	}
	cout << '\n';
}

int CheckPunctuationMarks(char symbol) {
	char punctuationMarks[11] = { ',', ';', ':', '-', '"', '(', '!', '?', ' ', '.' };
	for (int j = 0; j < 11; j++) {
		if (symbol == punctuationMarks[j]) {
			return true;
			break;
		}
	}
	return false;
}

int CheckCapitalsLetters(char symbol) {
	int codeASCII = (int)symbol;
	if ((codeASCII > 64 && codeASCII < 91))
		return true;
	else if ((codeASCII > 96 && codeASCII < 123))
		return false;


}

int CheckDigit(char symbol) {
	int c[10] = { '1', '2', '3', '4', '5', '6', '7', '8', '9', '0' };
	bool check = false;
	for (int i = 0; i < 10; i++) {
		if (symbol == c[i])
			check = true;
	}
	return check;
}

void CorrectionPunctuationError(char* temp, char* arr) {
	int index = 0;
	for (int i = 0; i < sizeCharArray * 3 - 1; i++) {
		bool checkPoint = true;
		if (arr[i] == '\0')
			break;
		if (CheckPunctuationMarks(arr[i])) {
			if (index != 0) {
				temp[index++] = arr[i];
				int count = 0;
				for (int j = i + 1; j < sizeCharArray * 3 - 1; j++) {
					if (arr[i] == ' ' && CheckPunctuationMarks(arr[j])) {
						index--;
						i = j - 1;
						break;
					}
					if (arr[i] == '.' && checkPoint) {
						if (arr[j] == '.')
							count++;
						if (arr[j] != '.') {
							if (count == 2) {
								temp[index++] = '.';
								temp[index++] = '.';
							}
							checkPoint = false;
						}
					}
					if (!CheckPunctuationMarks(arr[j])) {
						if (arr[i] != ' ') {
							temp[index++] = ' ';
						}
						i = j - 1;
						break;
					}
				}
			}
		}
		else {
			temp[index++] = arr[i];
		}
	}
}

void CorrectionSpellingError(char* temp) {
	for (int i = 0; i < sizeCharArray - 1; i++) {
		countSizeChar++;
		if (CheckDigit(temp[i]))
			continue;
		if (i == 0) {
			if (!CheckCapitalsLetters(temp[0]))
				temp[0] = (char)((int)temp[0] - 32);
		}
		else if (!CheckPunctuationMarks(temp[i])) {
			if (temp[i - 1] != ' ' || (temp[i - 2] != '.' && temp[i - 2] != '?' && temp[i - 2] != '!')) {
				if (CheckCapitalsLetters(temp[i]))
					temp[i] = (unsigned char)((int)temp[i] + 32);
			}
			else if (temp[i - 2] == '.' || temp[i - 2] == '?' || temp[i - 2] == '!') {
				if (!CheckCapitalsLetters(temp[i]))
					temp[i] = (unsigned char)((int)temp[i] - 32);
			}
		}
		if (temp[i] == '\0') {
			break;
		}
	}
}

void CreatCharArray(char* arr, bool keyInput) {
	int count = 0;
	if (keyInput) {
		cout << "Введите строку: ";
		cin.ignore();
		cin.getline(arr, sizeCharArray * 3);
	}
	else {
		char symbol;
		ifstream file("text.txt");
		while (file.get(symbol)) {
			if (symbol == '\0') {
				arr[count++] = symbol;
				break;
			}
			arr[count++] = symbol;
		}
		file.close();
	}
}

void PrintWordsWithoutNumbers(char* temp) {
	bool checkDigit = false;
	int startWord = 0;
	for (int i = 0; i < sizeCharArray - 1; i++) {
		if (!CheckPunctuationMarks(temp[i])) {
			int codeASCII = (int)temp[i];
			if (codeASCII > 47 && codeASCII < 58) {
				checkDigit = true;
			}
		}
		else {
			if (!checkDigit && startWord != i) {
				for (int j = startWord; j < i; j++)
					cout << temp[j];
				cout << ' ';
			}
			checkDigit = false;
			startWord = i + 1;
		}
	}
}

void PrintWordsReverse(char* temp) {
	int countSymbol = 0;
	char words[10] = { 0 };
	for (int i = countSizeChar - 2; i > -1; i--) {
		if (temp[i] == '\0') {
			continue;
		}
		if (!CheckPunctuationMarks(temp[i])) {
			words[countSymbol++] = temp[i];
		}
		if (CheckPunctuationMarks(temp[i]) || i == 0) {
			for (int j = countSymbol - 1; j > -1; j--) {
				if (words[j] == '\0')
					continue;
				cout << words[j];
			}
			if (temp[i] == ' ')
				cout << " ";
			fill(words, words + 10, 0);
			countSymbol = 0;
		}
	}
}

void PrintLenWordSymbol(char* temp) {
	int countLenWord = 0;
	for (int i = 0; i < countSizeChar - 1; i++) {
		if (!CheckPunctuationMarks(temp[i])) {
			cout << temp[i];
			countLenWord++;
		}
		if (temp[i] == ' ' || i + 1 == countSizeChar - 1) {
			cout << " количество символов этого слова: " << countLenWord << endl;
			countLenWord = 0;
		}
	}
}

void PrintReplacingFirstLetter(char* temp) {
	for (int i = 0; i < countSizeChar - 1; i++) {
		if (temp[i - 1] == ' ' || i == 0) {
			if (CheckDigit(temp[i]))
				cout << temp[i];
			else if (CheckCapitalsLetters(temp[i]))
				cout << (char)((int)temp[i] + 32);
			else
				cout << temp[i];
		}
		else
			cout << temp[i];

	}
}

void AlgorithmKMP(char* temp, char* subStr) {
	int changeIndexArray[sizeSubStr];
	int countSize = 1;
	changeIndexArray[0] = 0;
	int left = 0;
	for (int right = 1; right < sizeSubStr; right++) {
		if (subStr[right] == '\0')
			break;
		if (subStr[right] == subStr[left]) {
			changeIndexArray[right] = ++left;
		}
		else {
			if (left == 0) {
				changeIndexArray[right] = 0;
			}
			else {
				left = changeIndexArray[left - 1];
				if (right + 1 == sizeSubStr) {
					right--;
				}
			}
		}
		countSize++;
	}

	int indexSubStr = 0;
	bool check = false;
	for (int indexStr = 0; indexStr < countSizeChar - 1; indexStr++) {
		if (subStr[indexSubStr] == temp[indexStr]) {
			indexSubStr++;
			if (indexSubStr == countSize) {
				check = true;
				cout << (indexStr + 1) - indexSubStr + 1 << " ";
			}
		}
		else {
			if (indexSubStr > 0) {
				indexSubStr = changeIndexArray[indexSubStr - 1];
				indexStr--;
			}
		}
	}
	if (!check) {
		cout << "к сожалению такой подстроки нету :(";
	}
}

void LineSearchSubStr(char* temp, char* subStr) {
	int countSize = 0, indexSubStr = 0;
	for (int i = 0; i < sizeSubStr; i++) {
		if (subStr[i] == '\0')
			break;
		countSize++;
	}
	bool check = false;
	for (int i = 0; i < countSizeChar - 1; i++) {
		if (temp[i] == '\0')
			break;
		if (temp[i] == subStr[indexSubStr]) {
			indexSubStr++;
			for (int j = i + 1; j < countSizeChar - 1; j++) {
				if (temp[j] == subStr[indexSubStr]) {
					indexSubStr++;
					if (indexSubStr == countSize) {
						check = true;
						cout << (j + 1) - indexSubStr + 1 << " ";
						indexSubStr = 0;
						break;
					}
				}
				else {
					indexSubStr = 0;
					break;
				}
			}
		}
	}
	if (!check)
		cout << "к сожалению такой подстроки нету :(";
}

int mainLab4() {
	setlocale(LC_ALL, ".1251");

	bool checkExit = false;
	while (!checkExit) {
		char temp[sizeCharArray] = { 0 };
		char arr[sizeCharArray * 3] = { 0 };

		int menuItemChoice = 0;
		MenuLab4(1);
		cin >> menuItemChoice;
		while (menuItemChoice < 1 || menuItemChoice > 2) {
			MenuLab4(1);
			cin >> menuItemChoice;
		}
		if (menuItemChoice == 1) {
			CreatCharArray(arr, false);
			cout << "Текст из файла: " << endl;
			PrintCharArray(arr);
		}
		else {
			CreatCharArray(arr, true);
		}

		cout << "\nЗадание: Исправить все ошибки(пунктуационные и регистр)" << endl;
		CorrectionPunctuationError(temp, arr);
		CorrectionSpellingError(temp);
		PrintCharArray(temp);
		cout << "\n" << countSizeChar;
		system("pause");
		cout << "\nЗадание: Вывести слова из текста, не содержаших цифр" << endl;
		PrintWordsWithoutNumbers(temp);
		cout << "\n\n";
		system("pause");

		cout << "\nЗадание: Изменить в словах первый элемент регистр (прописной)" << endl;
		PrintReplacingFirstLetter(temp);
		cout << "\n\n";
		system("pause");

		cout << "\nЗадание: Вывести на экран слова последовательности в обратном порядке." << endl;
		PrintWordsReverse(temp);
		cout << "\n\n";
		system("pause");

		cout << "\nЗадание: Вывести на экран количество символов в каждом слове исходной последовательности." << endl;
		PrintLenWordSymbol(temp);
		cout << "\n\n";
		system("pause");


		cout << "\nЗадание: Поиск подстроки в строке" << endl;
		MenuLab4(2);
		cin >> menuItemChoice;
		while (menuItemChoice < 1 || menuItemChoice > 2) {
			MenuLab4(2);
			cin >> menuItemChoice;
		}

		cout << "Напишите подстроку какую бы вы хотели найти: ";
		char subStr[sizeSubStr] = { 0 };
		cin.ignore();
		cin.getline(subStr, sizeSubStr);
		cout << "Номер(а) символа(ов), где начинается подстрока: ";
		if (menuItemChoice == 1)
			AlgorithmKMP(temp, subStr);
		else
			LineSearchSubStr(temp, subStr);


		MenuLab4(3);
		cin >> menuItemChoice;
		while (menuItemChoice < 1 || menuItemChoice > 2) {
			MenuLab4(3);
			cin >> menuItemChoice;
		}
		if (menuItemChoice == 2)
			checkExit = true;
		else {
			system("cls");
			countSizeChar = 0;
		}
	}
	return 0;
}
