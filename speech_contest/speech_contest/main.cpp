#include<iostream>
using namespace std;
#include<string>
#include "speechManager.h"


int main()
{
	SpeechManager sm;
	/*for (map<int, Speaker>::iterator it_begin = sm.speaker.begin(); it_begin != sm.speaker.end(); it_begin++)
	{
		cout << "选手编号：" << it_begin->first 
			<< "\t选手姓名：" << it_begin->second.s_name 
			<< "\t选手得分：" << it_begin->second.s_score[0] << endl;
	}*/

	while (true)
	{
		sm.showMenu();

		int choice = 0;
		cout << "请输入用户的选择：";
		cin >> choice;

		switch (choice)
		{
		case 1:		//开始演讲比赛
			sm.startSpeech();
			break;
		case 2:		//查看往届记录
			sm.showRecord();
			break;
		case 3:		//清空比赛记录
			sm.clearRecord();
			break;
		case 0:		//退出系统
			sm.exitSystem();
			break;
		default:	
			system("cls");
			break;
		}
	}
	


	system("pause");
	return 0;
}