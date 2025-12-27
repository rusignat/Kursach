#include <iostream>
#include "Header.h"

union data_F {
	float floatData;
	int dataIntF;
} f = { 0 };


union dataD {
	double doubleData;
	int dataIntD[2];
} d = { 0 };

void MenuLab1() {
	std::cout << "Пункт 1: ДЗ" << std::endl
		<< "Пункт 2: ЗАДАНИЕ 1" << std::endl
		<< "Пункт 3: ЗАДАНИЕ 2" << std::endl
		<< "Пункт 4: ЗАДАНИЕ 3" << std::endl
		<< "Пункт 5: ЗАДАНИЕ 4" << std::endl
		<< "Пункт 6: ЗАДАНИЕ 5" << std::endl;
}

int mainLab1() {
	setlocale(0, "");
	bool checkExit = true;
	while (checkExit) {
		MenuLab1();
		int checkMain;
		std::cout << "Выберите пункт меню: ";
		std::cin >> checkMain;
		while (checkMain < 1 || checkMain > 6) {
			MenuLab1();
			std::cout << "Выберите пункт меню: ";
			std::cin >> checkMain;
		}
		switch (checkMain) {
		case(1): {
			// ДЗ: 
			int dz;
			std::cout << "Введите целое число: ";
			std::cin >> dz;

			int colvob = sizeof(dz) * 8;
			unsigned int mask = 1 << (colvob - 1);

			std::cout << "Двоичная запись числа с измененным старшим битом на 0: \n";
			for (int i = 0; i < colvob; i++) {
				if (i % 8 == 0 && i != 0)
					std::cout << " ";
				if (i == 0)
					std::cout << "0";
				else if (dz & mask >> i)
					std::cout << "1";
				else
					std::cout << "0";
			}
			break;
		}
		case(2): {
			// 1 задание: Вывести, сколько памяти (в байтах) на вашем компьютере отводится под различные типы данных со спецификаторами и без: int, short int, long int, float, double, long double, char и bool.
			std::cout << "\n\n" << "Задание 1: Вывести, сколько памяти (в байтах) на вашем компьютере отводится под различные типы данных" << std::endl;


			int chisloInt;
			short chisloShortInt;
			long chisloLongInt;
			float chisloFloat;
			double chisloDouble;
			long double chisloLongDouble;
			char chisloChar;
			bool chisloDool;

			std::cout << "Размер типа данных int(байт): " << sizeof(chisloInt) << std::endl
				<< "Размер типа данных short int(байт): " << sizeof(chisloShortInt) << std::endl
				<< "Размер типа данных long int(байт): " << sizeof(chisloLongInt) << std::endl
				<< "Размер типа данных float(байт): " << sizeof(chisloFloat) << std::endl
				<< "Размер типа данных double(байт): " << sizeof(chisloDouble) << std::endl
				<< "Размер типа данных long double(байт): " << sizeof(chisloLongDouble) << std::endl
				<< "Размер типа данных char(байт): " << sizeof(chisloChar) << std::endl
				<< "Размер типа данных bool(байт): " << sizeof(chisloDool);
			break;
		}
		case(3): {

			// 2 задание: Вывести на экран двоичное представление в памяти (все разряды) целого числа.При выводе необходимо визуально обозначить знаковый разряд и значащие разряды отступами.
			std::cout << "\n\nЗадание 2: Вывести на экран двоичное представление в памяти (все разряды) целого числа: " << std::endl;


			int intNum;
			std::cout << "\nВведите целое число: ";
			std::cin >> intNum;

			int dlin = sizeof(intNum) * 8;
			unsigned int mask1 = 1 << (dlin - 1);
			for (int i = 0; i < dlin; i++) {
				if (i % 8 == 0 && i != 0)
					std::cout << " ";
				if (intNum & mask1 >> i)
					std::cout << "1";
				else
					std::cout << "0";

			}
			break;
		}
		case(4): {
			//3 задание: Вывести на экран двоичное представление в памяти (все разряды) типа float
			std::cout << "\n\nЗадание 3:  Вывести на экран двоичное представление в памяти (все разряды) типа float";


			float floatNum;
			std::cout << "\nВведите float число: ";
			std::cin >> floatNum;
			f.floatData = floatNum;
			int dlin1 = sizeof(floatNum) * 8;
			unsigned int mask2 = 1 << (dlin1 - 1);
			for (int i = 0; i < dlin1; i++) {
				if (i == 1 || i == 9 || i == 10)
					std::cout << " ";
				if (f.dataIntF & mask2 >> i)
					std::cout << "1";
				else
					std::cout << "0";

			}
			break;
		}
		case(5): {
			//4 задание: Вывести на экран двоичное представление в памяти (все разряды) типа double
			std::cout << "\n\nЗадание 4:  Вывести на экран двоичное представление в памяти (все разряды) типа double";


			double doubleNum;
			std::cout << "\nВведите double число: ";
			std::cin >> doubleNum;
			d.doubleData = doubleNum;
			int lenDoubleBite = sizeof(double) * 8 / 2;
			unsigned int maskDouble = 1 << (lenDoubleBite - 1);

			for (int j = std::size(d.dataIntD) - 1; j > -1; j--) {
				for (int i = 0; i < lenDoubleBite; i++) {
					if (((i == 1 && d.doubleData < 0) || i == 12 || i == 13) && j == std::size(d.dataIntD) - 1)
						std::cout << " ";
					putchar(d.dataIntD[j] & maskDouble >> i ? '1' : '0');
				}
			}
			break;
		}
		case(6): {
			// 5 задание:  Реализовать возможность произвольного изменения любого бита в введенном числе (для всех типов данных) с использованием логических операций.	
			std::cout << "\n\nЗадание 5: Реализовать возможность произвольного изменения любого бита в введенном числе (для всех типов данных)";


			int	dataType = 0, bitInp = 0;
			std::cout << "\nВыберите какой тип данных вы будете использовать:" << std::endl
				<< "1) int" << std::endl
				<< "2) float" << std::endl
				<< "3) double" << std::endl
				<< "4) char" << std::endl;


			std::cin >> dataType;


			std::cout << "Введите число: ";

			int linInt = sizeof(int) * 8;
			unsigned int maskInt = 1 << (linInt - 1);

			int dlinFloat = sizeof(float) * 8;
			unsigned int maskFloat = 1 << (dlinFloat - 1);

			int linDouble = sizeof(double) * 8 / 2;
			unsigned int maskDouble = 1 << (linDouble - 1);

			if (dataType == 1) {
				int intInp;
				std::cin >> intInp;
				for (int i = 0; i < sizeof(intInp) * 8; i++) {
					if (i % 8 == 0 && i != 0)
						std::cout << " ";
					putchar(intInp & maskInt >> i ? '1' : '0');
				}

				std::cout << "\nкакой бит вы хотите заменить?: ";
				std::cin >> bitInp;

				intInp ^= 1 << (bitInp - 1);
				std::cout << "\nРезультат: " << intInp << " двоичный код числа = ";

				for (int i = 0; i < sizeof(intInp) * 8; i++) {
					if (i % 8 == 0 && i != 0)
						std::cout << " ";
					putchar(intInp & maskInt >> i ? '1' : '0');
				}
			}
			else if (dataType == 2) {
				float floatInp;
				std::cin >> floatInp;
				f.floatData = floatInp;
				//Возьмем значения переменных order_F и slid_byte_F, так как они не изменяются
				for (int i = 0; i < dlinFloat; i++) {
					if ((i == 1 && f.floatData < 0) || i == 9 || i == 10)
						std::cout << " ";
					putchar(f.dataIntF & maskFloat >> i ? '1' : '0');
				}
				std::cout << "\nкакой бит вы хотите заменить?: ";
				std::cin >> bitInp;

				f.dataIntF ^= 1 << (bitInp - 1);
				std::cout << "Результат: " << f.dataIntF << " двоичный код числа = ";
				for (int i = 0; i < dlinFloat; i++) {
					if ((i == 1 && f.floatData < 0) || i == 9 || i == 10)
						std::cout << " ";
					putchar(f.dataIntF & maskFloat >> i ? '1' : '0');
				}
			}

			else if (dataType == 3) {
				double doubleInp;
				std::cin >> doubleInp;
				d.doubleData = doubleInp;
				//Возьмем значения переменных order_D и slid_byte_D, так как они не изменяются
				for (int j = std::size(d.dataIntD) - 1; j > -1; j--) {
					for (int i = 0; i < linDouble; i++) {
						if (((i == 1 && d.doubleData < 0) || i == 12 || i == 13) && j == std::size(d.dataIntD) - 1)
							std::cout << " ";
						putchar(d.dataIntD[j] & maskDouble >> i ? '1' : '0');
					}
				}
				std::cout << "\nкакой бит вы хотите заменить?: ";
				std::cin >> bitInp;

				if (bitInp < 32)
					d.dataIntD[0] ^= 1 << (bitInp - 1);
				else
					d.dataIntD[1] ^= 1 << (bitInp - 1);
				std::cout << "\nРезультат: " << d.dataIntD[0] << d.dataIntD[0] << " двоичный код числа = ";
				for (int j = std::size(d.dataIntD) - 1; j > -1; j--) {
					for (int i = 0; i < linDouble; i++) {
						if (((i == 1 && d.doubleData < 0) || i == 12 || i == 13) && j == std::size(d.dataIntD) - 1)
							std::cout << " ";
						putchar(d.dataIntD[j] & maskDouble >> i ? '1' : '0');
					}
				}
			}

			else if (dataType == 4) {
				char charInp;
				std::cin >> charInp;
				int intChar = charInp;
				int lenBiteC = sizeof(charInp) * 8;
				int slidBiteC = 1 << (lenBiteC - 1);
				for (int i = 0; i < lenBiteC; i++)
					putchar(intChar & slidBiteC >> i ? '1' : '0');

				std::cout << "\nкакой бит вы хотите заменить?: ";
				std::cin >> bitInp;

				intChar ^= 1 << (bitInp - 1);
				printf("\nРезультат: %c", intChar);
				std::cout << " двоичный код числа: ";
				for (int i = 0; i < lenBiteC; i++)
					putchar(intChar & slidBiteC >> i ? '1' : '0');

			}
			break;
		}
		}

		std::cout << "\n1: Вернуться в главное меню" << std::endl
			<< "2: Закрыть программу" << std::endl;
		int checkSecondMain;
		std::cout << "Выберите пункт меню: ";
		std::cin >> checkSecondMain;
		while (checkSecondMain < 1 || checkSecondMain > 2) {
			std::cout << "\n1: Вернуться в главное меню" << std::endl
				<< "2: Закрыть программу" << std::endl;
			std::cout << "Выберите пункт меню: ";
			std::cin >> checkSecondMain;
		}
		if (checkSecondMain == 2)
			checkExit = false;
	}
	return 0;
}
