#include<iostream>
#include<string>
#include<vector>
#include<cmath>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::vector;
using std::string;

vector<int> data;

void readInput()
{
	data.clear();
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		std::vector<std::string> ll;
		StrUtils::tokenize(ss, ",", ll);
		for(string s : ll)
			data.push_back(stol(s));
	}
	inf.close();
}

void part1()
{
	readInput();
	data[1] = 12;
	data[2] = 2;

	long answer1 = 0;

	int i = 0;
	bool done = false;
	while(!done)
	{
		int op = data[i];
		if(op == 99) break;
		int i1 = data[data[i+1]];
		int i2 = data[data[i+2]];
		if(op == 1)
			data[data[i+3]] = i1 + i2;
		else
			data[data[i+3]] = i1 * i2;
		i += 4;
	}

	answer1 = data[0];

	cout << "PART1 answer = " << answer1 << endl;
}

void part2()
{
	bool done = false;
	for(int x = 0; x < 100; x++)
	{
		for(int y = 0; y < 100; y++)
		{
			readInput();
			data[1] = x;
			data[2] = y;

			int i = 0;
			bool done = false;
			while(!done)
			{
				int op = data[i];
				if(op == 99) break;
				int i1 = data[data[i+1]];
				int i2 = data[data[i+2]];
				if(op == 1)
					data[data[i+3]] = i1 + i2;
				else
					data[data[i+3]] = i1 * i2;
				i += 4;
			}

			if(data[0] == 19690720)
			{
				long answer2 = 100 * x + y;
				cout << "PART2 answer = " << answer2 << endl;
				return;
			}
		}
	}
}

int main()
{
	part1();
	part2();
	return 0;
}
