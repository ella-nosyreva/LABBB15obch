#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define NAME_LEN 50
#define GREETING_LEN 128
#define TARGET_LEN 40

static void clear_newline(char* s);
static void run_task1(void);
static void run_task2(void);

int main(void) {
	int choice;

	system("chcp 1251 > nul");
	setlocale(LC_CTYPE, "RUS");

	do {
		printf("\nРабота 15. Строка как массив символов (Практическая часть)\n");
		printf("1 - Задание 1 (приветствие, имя заглавными, длина 40 с '!')\n");
		printf("2 - Задание 2 (модификация имени в приветствии)\n");
		printf("0 - Выход\n");
		printf("Ваш выбор: ");

		if (scanf("%d", &choice) != 1) {
			printf("Ошибка ввода пункта меню.\n");
			return 1;
		}
		while (getchar() != '\n') {
		}

		switch (choice) {
		case 1:
			run_task1();
			break;
		case 2:
			run_task2();
			break;
		case 0:
			printf("Завершение программы.\n");
			break;
		default:
			printf("Неверный пункт меню.\n");
			break;
		}
	} while (choice != 0);

	return 0;
}

static void clear_newline(char* s) {
	if (s != NULL) {
		s[strcspn(s, "\r\n")] = '\0';
	}
}

static void run_task1(void) {
	char name[NAME_LEN];
	char upper_name[NAME_LEN];
	char greeting[GREETING_LEN];
	size_t i;
	size_t len;

	puts("Пожалуйста, введите ваше имя: ");
	if (fgets(name, sizeof(name), stdin) == NULL) {
		printf("Ошибка ввода имени.\n");
		return;
	}
	clear_newline(name);

	if (name[0] == '\0') {
		printf("Введена пустая строка.\n");
		return;
	}

	strcpy(greeting, "Привет, ");
	strcat(greeting, name);
	puts(greeting);

	for (i = 0; name[i] != '\0'; i++) {
		upper_name[i] = (char)toupper((unsigned char)name[i]);
	}
	upper_name[i] = '\0';

	strcpy(greeting, "Привет, ");
	strcat(greeting, upper_name);

	len = strlen(greeting);
	while (len < TARGET_LEN && len + 1 < sizeof(greeting)) {
		greeting[len] = '!';
		len++;
		greeting[len] = '\0';
	}

	puts(greeting);
}

static void run_task2(void) {
	char name[NAME_LEN];
	char mod_name[GREETING_LEN];
	char greeting[GREETING_LEN];
	size_t i;
	size_t j;

	puts("Пожалуйста, введите ваше имя: ");
	if (fgets(name, sizeof(name), stdin) == NULL) {
		printf("Ошибка ввода имени.\n");
		return;
	}
	clear_newline(name);

	if (name[0] == '\0') {
		printf("Введена пустая строка.\n");
		return;
	}

	j = 0;
	for (i = 0; name[i] != '\0' && j + 2 < sizeof(mod_name); i++) {
		if (name[i] == 'а' || name[i] == 'А') {
			mod_name[j] = '@';
			j++;
		}
		else {
			mod_name[j] = name[i];
			j++;
		}
	}
	mod_name[j] = '\0';

	strcpy(greeting, "Привет, ");
	strcat(greeting, mod_name);
	strcat(greeting, "!");
	puts(greeting);
}