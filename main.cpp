#define _CRT_SECURE_NO_WARNINGS 1
#include "homework.h"
#include <iostream>
#include <fstream>
#include <string>

int main() {
	HomeworkManager hm;
	hm.load();
	while (1) {
		menu();
		int opt;
		std::cin >> opt;

		switch (opt) {
		case 1:
			hm.showAll();
			break;
		case 2:
			addHomework(hm);
			break;
		case 3:
			DeleteHomework(hm);
			break;
		case 4:
			Show_assignments_due_soon(hm);
			break;
		case 5:
			clearallHomework(hm);
			break;
		case 0:
			std::cout << "Exit successfully" << std::endl;
			return 0;
			break;
		default:
			std::cout << "please try input again" << std::endl;

		}
	}
	

	return 0;
}