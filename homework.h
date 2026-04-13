#define _CRT_SECURE_NO_WARNINGS 1
#include <iostream>
#include <vector>
struct  HomeWork
{
	std::string object;
	std::string content;
	std::string due_month;
	std::string due_day;
};

class HomeworkManager {
private:
	std::vector <HomeWork> List;

public:
	void load(); //从文件中内容读到List里
	void showAll(); //展示全部作业
	void remove(int index); //删除作业
	void save();
	bool is_empty();
	int getsize();
	void add(std::string object,std::string content,std::string due_month,std::string due_day); //添加一条作业
	HomeWork& get(int index);//返回下标作业的引用
	void clearAll();
};

void menu();
void addHomework(HomeworkManager& hm);
void DeleteHomework(HomeworkManager& hm);
void clearallHomework(HomeworkManager & hm);
void Show_assignments_due_soon(HomeworkManager& hm);
extern int Month_day[13] ;
