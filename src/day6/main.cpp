#include<iostream>
#include<string>
#include<vector>
#include<map>
#include<set>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::string;
using std::vector;
using std::set;
using std::map;

set<string> names;
map<string, string> orbits;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("test_input1.txt");
	//ReadFile inf("test_input2.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		vector<string> ll;
		StrUtils::tokenize(ss, ")", ll);
		orbits[ll[1]] = ll[0];
		names.emplace(ll[0]);
		names.emplace(ll[1]);
	}
	inf.close();
}

void part1()
{
	int answer1 = 0;
	for(string name : names)
	{
		if(orbits.count(name) == 0) continue;
		string nam = orbits[name];
		int cnt = 1;
		while(true)
		{
			if(orbits.count(nam) == 0) break;
			nam = orbits[nam];
			cnt++;
		}
		answer1 += cnt;
	}
	cout << "PART1 answer = " << answer1 << endl;
}

void createList(string name, set<string> &ll)
{
	string nam = orbits[name];
	while(true)
	{
		ll.emplace(nam);
		if(orbits.count(nam) == 0) break;
		nam = orbits[nam];
	}
}

void part2()
{
	set<string> list1, list2;
	createList("YOU", list1);
	createList("SAN", list2);

	int answer2 = 0;
	for(string n : names)
	{
		int ii = list1.count(n);
		ii += list2.count(n);
		if(ii == 1)
			answer2++;
	}
	cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	readInput();
	part1();
	part2();
	return 0;
}
