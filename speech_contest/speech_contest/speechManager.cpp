#include "speechManager.h"

SpeechManager::SpeechManager()
{
	this->initSpeech();		//初始化容器
	this->createSpeaker();		//创建选手
	this->loadRecord();		//加载往届记录
}

//显示菜单
void SpeechManager::showMenu()
{
	cout << "******************************" << endl;
	cout << "*******欢迎参加演讲比赛*******" << endl;
	cout << "******* 1.开始演讲比赛 *******" << endl;
	cout << "******* 2.查看往届记录 *******" << endl;
	cout << "******* 3.清空比赛记录 *******" << endl;
	cout << "******* 0.退出比赛程序 *******" << endl;
	cout << "******************************" << endl;
	cout << endl;
}

//初始化容器
void SpeechManager::initSpeech()
{
	this->v1.clear();
	this->v2.clear();
	this->s_victory.clear();
	this->speaker.clear();
	this->iter = 1;
	this->s_record.clear();
}

//创建选手
void SpeechManager::createSpeaker()
{
	string name_seed = "ABCDEFGHIJKL";
	for (int i = 0; i < 12; i++)
	{
		Speaker s;
		string name = "选手";
		name += name_seed[i];
		s.s_name = name;
		for (int j = 0; j < 2; j++)
		{
			s.s_score[j] = 0.0;
		}

		this->v1.push_back(i + 10001);
		this->speaker.insert(make_pair(i + 10001, s));
	}
}

//开始比赛
void SpeechManager::startSpeech()
{
	//第一轮比赛

	//1.抽签
	this->speechDraw();

	//2.比赛
	this->speechContest();

	//3.显示晋级结果
	this->showScore();
	this->showMenu();

	//第二轮比赛
	this->iter++;

	//1.抽签
	this->speechDraw();

	//2.比赛
	this->speechContest();

	//3.显示最终结果
	this->showScore();
	this->showMenu();

	//把最终结果保存到文件中
	this->saveRecord();

	//重置比赛
	this->initSpeech();		//初始化容器
	this->createSpeaker();		//创建选手
	this->loadRecord();		//加载往届记录

	cout << "本届比赛已完成" << endl;
	system("pause");
	system("cls");

}

//抽签
void SpeechManager::speechDraw()
{
	srand((unsigned int)time(NULL));
	cout << "第" << this->iter << "轮抽签开始" << endl;
	cout << "演讲顺序如下：" << endl;
	if (this->iter == 1)
	{
		random_shuffle(v1.begin(), v1.end());
		for (vector<int>::iterator pos = v1.begin(); pos != v1.end(); pos++)
		{
			cout << *pos << " ";
		}
		cout << endl;
	}
	else
	{
		random_shuffle(v2.begin(), v2.end());
		for (vector<int>::iterator pos = v2.begin(); pos != v2.end(); pos++)
		{
			cout << *pos << " ";
		}
		cout << endl;
	}
	cout << endl;
	system("pause");
	
}

//比赛
void SpeechManager::speechContest()
{
	cout << "-----第" << this->iter << "轮比赛开始-----" << endl;
	cout << endl;

	//创建一个选手分组的容器
	multimap<double, int, greater<double>> group_speaker;

	vector<int> v_contest;		//创建一个比赛的容器
	if (this->iter == 1)
	{
		v_contest = v1;
	}
	else
	{
		v_contest = v2;
	}

	int num = 0;
	for (vector<int>::iterator it_begin = v_contest.begin(); it_begin != v_contest.end(); it_begin++)
	{
		num++;

		deque<double> d;
		//cout << *it_begin << " ";
		for (int i = 0; i < 10; i++)
		{
			double score = (rand() % 401 + 600.0) / 10.0;
			//cout << score << " ";
			d.push_back(score);
		}
		sort(d.begin(), d.end(), greater<double>());
		d.pop_front();
		d.pop_back();
		double average = accumulate(d.begin(), d.end(), 0.0) / (double)d.size();
		this->speaker[*it_begin].s_score[this->iter - 1] = average;

		group_speaker.insert(make_pair(average, *it_begin));
		if (num % 6 == 0)
		{
			//显示小组得分
			cout << "第" << num / 6 << "小组的比赛得分" << endl;
			for (multimap<double, int, greater<double>>::iterator pos = group_speaker.begin(); pos != group_speaker.end(); pos++)
			{
				cout << "选手编号：" << pos->second << "\t\t选手姓名：" << this->speaker[pos->second].s_name << "\t\t选手得分：" << pos->first << endl;
			}
			cout << endl;

			int count = 0;
			//取前三名
			for (multimap<double, int, greater<double>>::iterator pos = group_speaker.begin(); pos != group_speaker.end() && count < 3; pos++, count++)
			{
				if (this->iter == 1)
				{
					v2.push_back(pos->second);
				}
				else
				{
					s_victory.push_back(pos->second);
				}
			}
			group_speaker.clear();
		}

	}
	
	cout << "-----第" << this->iter << "轮比赛结束-----" << endl;
	system("pause");
	cout << endl;

}

//显示得分
void SpeechManager::showScore()
{
	cout << "-----第" << this->iter << "轮晋级结果-----" << endl;
	vector<int> v;
	if (this->iter == 1)
	{
		v = v2;
	}
	else
	{
		v = s_victory;
	}
	for (vector<int>::iterator it_begin = v.begin(); it_begin != v.end(); it_begin++)
	{
		cout << "选手编号：" << *it_begin << "\t\t选手姓名：" << this->speaker[*it_begin].s_name << "\t\t选手得分：" << this->speaker[*it_begin].s_score[this->iter - 1] << endl;
	}
	cout << endl;

	system("pause");
	system("cls");
}

//保存记录
void SpeechManager::saveRecord()
{
	ofstream ofs;
	//以追加的方式写文件
	ofs.open("speech.csv", ios::out | ios::app);
	for (vector<int>::iterator pos = s_victory.begin(); pos != s_victory.end(); pos++)
	{
		ofs << *pos << "," << this->speaker[*pos].s_score[1] << ",";
	}
	ofs << endl;
	ofs.close();
	this->fileIsEmpty = false;
	cout << "文件记录已经保存" << endl;
}

//加载记录
void SpeechManager::loadRecord()
{
	//文件不存在
	ifstream ifs;
	ifs.open("speech.csv", ios::in);
	if (!ifs.is_open())
	{
		//cout << "文件不存在" << endl;
		ifs.close();
		return;
	}

	//文件为空
	char ch;
	ifs >> ch;
	if (ifs.eof())
	{
		//cout << "文件为空" << endl;
		this->fileIsEmpty = true;
		ifs.close();
		return;
	}

	ifs.putback(ch);	//读出去的字符依然要放进来
	this->fileIsEmpty = false;

	vector<string> v;
	string data;
	int iter = 0;
	while (ifs >> data)
	{
		//cout << data << endl;
		//10004, 86.4, 10006, 82.325, 10011, 77.8,
		//字符串的截取
		int pos = -1;
		int start = 0;
		while (true)
		{
			pos = data.find(",", start);	
			if (pos == -1)
			{
				break;
			}
			string temp = data.substr(start, pos - start);		//截取字符串
			v.push_back(temp);
			//cout << temp << endl;
			start = pos + 1;
		}
		this->s_record.insert(make_pair(iter, v));
		iter++;
	}

	ifs.close();
}

//显示往届记录
void SpeechManager::showRecord()
{
	if (this->fileIsEmpty)
	{
		cout << "文件不存在或者为空" << endl;
		system("pause");
		system("cls");
		return;
	}
	for (int i = 0; i < this->s_record.size(); i++)
	{
		cout << "-----第" << i + 1 << "届记录-----" << endl;
		cout << "冠军编号：" << this->s_record[i][0] << "\t\t冠军得分：" << this->s_record[i][1] << endl;
		cout << "亚军编号：" << this->s_record[i][2] << "\t\t亚军得分：" << this->s_record[i][3] << endl;
		cout << "季军编号：" << this->s_record[i][4] << "\t\t季军得分：" << this->s_record[i][5] << endl;
	}
	cout << endl;

	system("pause");
	system("cls");
}

//清空文件记录
void SpeechManager::clearRecord()
{
	cout << "确认清空？" << endl;
	cout << "1.是" << endl;
	cout << "2.否" << endl;
	int select = 0;
	cin >> select;
	if (select == 1)
	{
		//删除文件，并重新创建一个
		ofstream ofs("speech.csv", ios::trunc);
		ofs.close();
		this->fileIsEmpty = true;
		this->initSpeech();		//初始化容器
		this->createSpeaker();		//创建选手
		this->loadRecord();		//加载往届记录
		cout << "清空成功" << endl;
	}

	system("pause");
	system("cls");
}

//退出系统
void SpeechManager::exitSystem()
{
	cout << "退出系统成功" << endl;
	system("pause");
	exit(0);
}

SpeechManager::~SpeechManager()
{

}