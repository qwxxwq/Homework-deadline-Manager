#define _CRT_SECURE_NO_WARNINGS 1
#include "homework.h"
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <vector>

int Month_day[13] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };

//成员函数：打开文件，将所有作业存到容器中
void HomeworkManager:: load() {

	std::ifstream inputFile("homework.txt", std::ios::in);
	HomeWork homework;
	std::string line;
	while (std::getline(inputFile, line)) {                  //文件中的形式：科目|内容|月|日
		int pos1 = line.find('|');
		homework.object = line.substr(0, pos1);
		int pos2 = line.find('|', pos1 + 1);
		homework.content = line.substr(pos1 + 1, pos2 - pos1 - 1);
		int pos3 = line.find('|', pos2 + 1);
		homework.due_month = line.substr(pos2 + 1, pos3 - pos2 - 1);
		homework.due_day = line.substr(pos3 + 1);

		List.push_back(homework);

	}
	inputFile.close();
	return;
}

//展示全部作业   循环打印作业列表
void HomeworkManager::showAll() {

	if (!List.empty()) {  //列表非空
		// 按行阅读，按|切割
		//循环打印
		for (int i = 0; i < List.size(); i++) {
			std::cout << i+1<<". "<<List[i].object << ": " << List[i].content 
				<< "   截止： " << List[i].due_month << "-" << List[i].due_day << std::endl;
		};
	}
	else {
		std::cout << "The homework List is empty" << std::endl;
	}
	return ;
}
//成员函数：添加作业到列表
void HomeworkManager::add(std::string object, std::string content, std::string due_month, std::string due_day) {
	HomeWork homework;
	homework.object = object;
	homework.content = content;
	homework.due_month = due_month;
	homework.due_day = due_day;
	List.push_back(homework);
}

//成员函数：在列表中删去一条作业
void HomeworkManager::remove(int index) {
	if (index < 0 || index >= List.size()) {
		std::cout << "Index out of range" << std::endl;
		return;
	}
	List.erase(List.begin() + index);
}

//成员函数：将列表中数据写入文件
void HomeworkManager::save() {
	std::ofstream outputFile("homework.txt", std::ios::out);

	for (int i = 0; i < List.size(); i++) {
		outputFile << List[i].object << '|' << List[i].content << '|' << List[i].due_month << '|' << List[i].due_day << std::endl;
	}
	outputFile.close();
}

//成员函数：判断列表是否为空
bool HomeworkManager::is_empty() {
	return List.empty();
}

//成员函数：返回作业数目
int HomeworkManager::getsize() {
	return List.size();
}

//成员函数：返回某个下标的作业的引用
HomeWork& HomeworkManager::get(int index) {
	return List[index];
}

//成员函数： 清空List内存
void HomeworkManager::clearAll() {
	std::vector<HomeWork>().swap(List);  //用一个空的vector和List交换

	std::ofstream clearFile("homework.txt");

	clearFile.close();

}


//菜单
void menu() {
	std::cout << "-----------作业截止管理--------------" << std::endl;
	std::cout << "1.查看所有作业" << std::endl;
	std::cout << "2.添加新作业" << std::endl;
	std::cout << "3.删除已完成作业" << std::endl;
	std::cout << "4.查看近三天到期作业" << std::endl;
	std::cout << "5.清除所有作业" << std::endl;
	std::cout << "0.退出" << std::endl;
	std::cout << "-------------------------------------" << std::endl;
}





//添加新作业
void addHomework(HomeworkManager & hm) {
		std::string object, content, due_month, due_day;
		std::cout << "input the object: " << std::endl;
		std::cin >> object;
		std::cout << "input the content: " << std::endl;
		std::cin >> content;
		std::cout << "input the due_month: " << std::endl;
		std::cin >> due_month;
		std::cout << "input the due_day: " << std::endl;
		std::cin >> due_day;

		hm.add(object, content, due_month, due_day);
		hm.save();
		std::cout << "Added successfully" << std::endl;
	
}


 



//显示近三天到期作业
void Show_assignments_due_soon(HomeworkManager &hm) {
	if (hm.is_empty()) {
		std::cout << "The homework list is empty  " << std::endl;
		return;
	}
	
	time_t now = time(NULL);
	tm* t = localtime(&now);

	int cur_Month = t->tm_mon + 1;
	int cur_Day = t->tm_mday;                      //获得当前日期

	bool has_date = false;  //是否有即将到期作业

	//循环判断
	for(int i = 0;i<hm.getsize();i++) {

		HomeWork p = hm.get(i);
		int due_month = std::stoi(p.due_month);
		int due_day = std::stoi(p.due_day);

		
		//判断是否到期
		bool is_date = false;

		if (due_month == cur_Month) {
			if (due_day - cur_Day <= 3) {
				is_date = true;
			}
		}
		else {
			int day_remain = Month_day[cur_Month] - cur_Day + due_day;
			if (due_month == cur_Month + 1 && day_remain <= 3) {
				is_date = true;
			}
		}

		if (is_date) {
			std::cout <<  p.object << ": " << p.content
				<< "   截止： " << p.due_month << "-" << p.due_day << std::endl;
			has_date = true;
		}
	}

	if (!has_date) {
		std::cout << "No due homework soon" << std::endl;
	}
 }




//删除已完成作业
void DeleteHomework(HomeworkManager & hm) {
	if (hm.is_empty()) {
		std::cout << "The homework list is empty" << std::endl;
		return;
	}
	std::cout << "The homework List: " << std::endl;
	hm.showAll();

	std::cout << "Enter the homework number to delete: " << std::endl;
	int num;
	std::cin >> num;

	if (num<1 || num > hm.getsize()) {
		std::cout << "The input is failed" << std::endl;
		return;
	}

	hm.remove(num - 1);

	hm.save();

	std::cout << "delete successfully" << std::endl;
}

//清空作业
void clearallHomework(HomeworkManager& hm) {
	hm.clearAll();

	std::cout << "The homework has been cleared" << std::endl;
}


