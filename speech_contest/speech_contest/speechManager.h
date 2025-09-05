#pragma once
#include<iostream>
using namespace std;
#include<string>
#include "speaker.h"
#include<vector>
#include<map>
#include<deque>
#include<algorithm>
#include<functional>
#include<numeric>
#include<ctime>
#include<fstream>


class SpeechManager
{
public:
	SpeechManager();

	//显示菜单
	void showMenu();

	//初始化容器
	void initSpeech();

	//创建选手
	void createSpeaker();

	//开始比赛
	void startSpeech();

	//抽签
	void speechDraw();

	//比赛
	void speechContest();

	//显示得分
	void showScore();

	//保存记录
	void saveRecord();

	//加载记录
	void loadRecord();
	bool fileIsEmpty;

	//保存每届的记录，往届的记录以字符串的方式存储
	map<int, vector<string>> s_record;		

	//显示往届记录
	void showRecord();

	//清空文件记录
	void clearRecord();
	
	//退出系统
	void exitSystem();

	~SpeechManager();

	
	vector<int> v1;		//比赛选手 12人
	
	vector<int> v2;		//第一轮晋级人数

	vector<int> s_victory;		//胜利的前三名

	//存放编号以及具体选手的容器
	map<int, Speaker> speaker;
	//记录比赛轮数
	int iter;

};