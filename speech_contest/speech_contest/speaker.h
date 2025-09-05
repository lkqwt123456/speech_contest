#pragma once
#include<iostream>
using namespace std;
#include<string>

class Speaker
{
public:
	string s_name;
	//每位选手可能有两轮得分
	double s_score[2];
};
