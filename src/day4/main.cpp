#include<iostream>
#include<string>
using std::cout;
using std::endl;
using std::string;

bool isIncreasing(const string &ss)
{
	int i1 = std::stoi(ss.substr(0, 1));
	int i2 = std::stoi(ss.substr(1, 1));
	if(i2 < i1) return false;
	int i3 = std::stoi(ss.substr(2, 1));
	if(i3 < i2) return false;
	int i4 = std::stoi(ss.substr(3, 1));
	if(i4 < i3) return false;
	int i5 = std::stoi(ss.substr(4, 1));
	if(i5 < i4) return false;
	int i6 = std::stoi(ss.substr(5, 1));
	if(i6 < i5) return false;
	return true;
}

bool hasAdjDigitsP1(const string &ss)
{
	for(int i = 1; i < 6; i++)
		if(ss[i-1] == ss[i]) return true;
	return false;
}

bool hasAdjDigitsP2(const string &ss)
{
	if(ss[0] == ss[1] && ss[1] != ss[2]) return true;
	if(ss[0] != ss[1] && ss[1] == ss[2] && ss[2] != ss[3]) return true;
	if(ss[1] != ss[2] && ss[2] == ss[3] && ss[3] != ss[4]) return true;
	if(ss[2] != ss[3] && ss[3] == ss[4] && ss[4] != ss[5]) return true;
	if(ss[3] != ss[4] && ss[4] == ss[5]) return true;
	return false;
}

int main()
{
	int answer1 = 0;
	int answer2 = 0;
	for(int i = 138307; i <= 654504; i++)
	{
		string ss = std::to_string(i);
		if(isIncreasing(ss))
		{
			if(hasAdjDigitsP1(ss)) answer1++;
			if(hasAdjDigitsP2(ss)) answer2++;
		}
	}
	cout << "PART1 answer = " << answer1 << endl;
	cout << "PART2 answer = " << answer2 << endl;
	return 0;
}
