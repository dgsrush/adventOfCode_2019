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

void readInput(vector<long> &ll)
{
	ReadFile inf("input.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		ll.push_back(stol(ss));
	}
	inf.close();
}

long calc(long i) { return floor(i / 3.0) - 2; }

int main()
{
	vector<long> ll;
	readInput(ll);

	long answer1 = 0;
	long answer2 = 0;

	for(long i : ll)
	{
		long d = calc(i);
		answer1 += d;
		answer2 += d;
		while(1)
		{
			d = calc(d);
			if(d > 0)
				answer2 += d;
			else
				break;
		}
	}

	cout << "PART1 answer = " << answer1 << endl;
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
