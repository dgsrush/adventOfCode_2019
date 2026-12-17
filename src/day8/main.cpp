#include<iostream>
#include<map>
#include<string>
#include<vector>
#include<set>
#include<string.h>
#include"ReadFile.h"
#include"Utils.h"

using std::cout;
using std::endl;
using std::map;
using std::string;
using std::vector;
using std::set;

string data;
vector<int> all;
map<int,string> mp;

void readInput(const string &fileName)
{
	data = "";
	all.clear();
	mp.clear();
	ReadFile inf(fileName);
	inf.readLine(data);
	inf.close();
}

int count(const string &ss, char fnd)
{
	int cnt = 0;
	for(int i = 0; i < ss.length(); i++)
		if(ss[i] == fnd)
			cnt++;
	return cnt;
}

void part1(int cols, int rows, bool pout)
{
	int cnt = cols * rows;
	int st = 0;
	int layer = 1;

	while(st < data.length())
	{
		all.push_back(layer);
		mp[layer] = data.substr(st, cnt);
		st += cnt;
		layer++;
	}

	int min = INT_MAX;
	int minkey = 0;
	for(int key : all)
	{
		int cnt0 = count(mp[key],'0');
		if(cnt0 < min)
		{
			min = cnt0;
			minkey = key;
		}
	}

	string ss = mp[minkey];
	int cnt1 = count(ss,'1');
	int cnt2 = count(ss,'2');
	int ans1 = cnt1 * cnt2;

	if(pout)
		cout << "PART1 answer = " << ans1 << endl;
}

char getColor(int key, int rows, int cols, int row, int col)
{
	return mp[key][(cols * row) + col];
}

void part2(int cols, int rows)
{
	char pic[rows][cols];
	memset(pic, '0', sizeof(rows * cols));

	std::sort(all.begin(), all.end(), std::greater<int>());
	for(int key : all)
	{
		for(int r = 0; r < rows; r++)
		{
			for(int c = 0; c < cols; c++)
			{
				char clr = getColor(key, rows, cols, r, c);
				if(clr != '2')
					pic[r][c] = clr;
			}
		}
	}

	cout << "PART2 answer = " << endl;
	for(int r = 0; r < rows; r++)
	{
		for(int c = 0; c < cols; c++)
		{
			if(pic[r][c] == '1')
				cout << "*";
			else
				cout << " ";
		}
		cout << endl;
	}
	cout << endl;
}

int main()
{
	//readInput("test_input1.txt");
	//part1(3, 2, true);

	//readInput("test_input2.txt");
	//part1(2, 2, false);
	//part2(2, 2);

	readInput("input.txt");
	part1(25, 6, true);
	part2(25, 6);
	return 0;
}
