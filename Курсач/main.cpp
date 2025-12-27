#include <iostream>
#include <windows.h>
#include "Header.h"
using namespace std;
 
int main(){
	setlocale(0, "");
	int result;
	bool ExitMain = true;
	while (ExitMain) {
		cout << "Выберите дальнейшее действие: " << endl
			<< "1) Лабораторная работа №1" << endl
			<< "2) Лабораторная работа №2" << endl
			<< "3) Лабораторная работа №3" << endl
			<< "4) Лабораторная работа №4" << endl
			<< "Выбор: ";
		cin >> result;
		while (result > 4 || result < 1) {
			cout << "Выберите дальнейшее действие: " << endl
				<< "1) Лабораторная работа №1" << endl
				<< "2) Лабораторная работа №2" << endl
				<< "3) Лабораторная работа №3" << endl
				<< "4) Лабораторная работа №4" << endl
				<< "Выбор: ";
			cin >> result;
		}
		if (result == 1)
			mainLab1();
		else if (result == 2)
			mainLab2();
		else if (result == 3)
			mainLab3();
		else if (result == 4)
			mainLab4();
		cout << "Выберите дальнейшее действие: " << endl
			<< "1) Заново запустить программу(курсач)" << endl
			<< "2) Закрыть программу" << endl
			<< "Выбор: ";
		cin >> result;
		while (result > 2 || result < 1) {
			cout << "Выберите дальнейшее действие: " << endl
				<< "1) Заново запустить программу(курсач)" << endl
				<< "2) Закрыть программу" << endl
				<< "Выбор: ";
			cin >> result;
		}
		if (result == 1) {
			system("cls");
		}
		else {
			ExitMain = false;
		}
	}
	return 0;
}

