#include<iostream>
#include<string>
#include<vector>
#include<set>
#include<map>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::vector;
using std::set;
using std::map;
using std::string;

class Move
{
public:
	Move(string ss) { dir = ss[0]; cnt = std::stoi(ss.substr(1)); }
	void print() { cout << dir << " " << cnt << endl; }
	char dir;
	int cnt;
};

vector<Move> line1, line2;

string getKey(int x, int y) { return std::to_string(x) + " " + std::to_string(y); }

void readInput(string fname)
{
	line1.clear();
	line2.clear();
	ReadFile inf(fname);
	string ss;

	inf.readLine(ss);
	vector<string> ll;
	StrUtils::tokenize(ss, ",", ll);
	for(string s : ll)
		line1.emplace_back(s);

	inf.readLine(ss);
	ll.clear();
	StrUtils::tokenize(ss, ",", ll);
	for(string s : ll)
		line2.emplace_back(s);

	inf.close();
}

void compute(string fname)
{
	readInput(fname);

	set<string> set1, set2;
	map<string, int> stepMap1, stepMap2;
	int steps = 0;
	int cx = 0, cy = 0;

	for(Move m : line1)
	{
		if(m.dir == 'R')
		{
			for(int i = 0; i < m.cnt; i++)
			{
				steps++;
				cx++;
				string key = getKey(cx, cy);
				set1.emplace(key);
				stepMap1[key] = steps;
			}
		}
		else if(m.dir == 'L')
		{
			for(int i = 0; i < m.cnt; i++)
			{
				steps++;
				cx--;
				string key = getKey(cx, cy);
				set1.emplace(key);
				stepMap1[key] = steps;
			}
		}
		else if(m.dir == 'U')
		{
			for(int i = 0; i < m.cnt; i++)
			{
				steps++;
				cy--;
				string key = getKey(cx, cy);
				set1.emplace(key);
				stepMap1[key] = steps;
			}
		}
		else if(m.dir == 'D')
		{
			for(int i = 0; i < m.cnt; i++)
			{
				steps++;
				cy++;
				string key = getKey(cx, cy);
				set1.emplace(key);
				stepMap1[key] = steps;
			}
		}
	}

	cx = 0;
	cy = 0;
	steps = 0;
	for(Move m : line2)
	{
		if(m.dir == 'R')
		{
			for(int i = 0; i < m.cnt; i++)
			{
				steps++;
				cx++;
				string key = getKey(cx, cy);
				set2.emplace(key);
				stepMap2[key] = steps;
			}
		}
		else if(m.dir == 'L')
		{
			for(int i = 0; i < m.cnt; i++)
			{
				steps++;
				cx--;
				string key = getKey(cx, cy);
				set2.emplace(key);
				stepMap2[key] = steps;
			}
		}
		else if(m.dir == 'U')
		{
			for(int i = 0; i < m.cnt; i++)
			{
				steps++;
				cy--;
				string key = getKey(cx, cy);
				set2.emplace(key);
				stepMap2[key] = steps;
			}
		}
		else if(m.dir == 'D')
		{
			for(int i = 0; i < m.cnt; i++)
			{
				steps++;
				cy++;
				string key = getKey(cx, cy);
				set2.emplace(key);
				stepMap2[key] = steps;
			}
		}
	}

	int answer1 = INT_MAX;
	int answer2 = INT_MAX;
	for(string s : set1)
	{
		if(set2.count(s) == 1)
		{
			vector<string> ll;
			StrUtils::tokenize(s, " ", ll);

			int ii = abs(std::stoi(ll[0])) + abs(std::stoi(ll[1]));
			answer1 = std::min(answer1, ii);

			ii = stepMap1[s] + stepMap2[s];
			answer2 = std::min(answer2, ii);
		}
	}
	cout << "PART1 answer = " << answer1 << endl;
	cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	compute("input.txt");
	return 0;
}
