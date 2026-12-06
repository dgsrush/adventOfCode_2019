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

vector<long> data;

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
			data.push_back(std::stol(s));
	}
	inf.close();
}

vector<int> inputs = {5};
int inputIndex = 0;

void part1()
{
	readInput();

	long answer1 = 0;
	long i = 0;
	bool done = false;
	while(!done)
	{
		long op = data[i];
		string sop = std::to_string(op);
		while(sop.length() < 5)
			sop = "0" + sop;

		op = std::stol(sop.substr(3));
		if(op == 99) break; //halt

		//int p3mode = std::stoi(sop.substr(0,1));
		int p2mode = std::stoi(sop.substr(1,1));
		int p1mode = std::stoi(sop.substr(2,1));

		if(op == 1) //add
		{
			long in1 = data[data[i+1]]; //input 1
			if(p1mode) in1 = data[i+1];

			long in2 = data[data[i+2]]; //input 2
			if(p2mode) in2 = data[i+2];

			long out = data[i+3];		//output
			data[out] = in1 + in2;
			i += 4;
		}

		else if(op == 2) //multiply
		{
			long in1 = data[data[i+1]]; //input 1
			if(p1mode) in1 = data[i+1];

			long in2 = data[data[i+2]]; //input 2
			if(p2mode) in2 = data[i+2];

			long out = data[i+3];		//output
			data[out] = in1 * in2;
			i += 4;
		}

		else if(op == 3) //read input
		{
			long out = data[i+1];		//output
			data[out] = inputs[inputIndex];
			inputIndex++;
			i += 2;
		}

		else if(op == 4) //write output
		{
			long out = data[i+1];		//output
			cout << "OUTPUT: " << data[out] << endl;
			answer1 = data[out];
			i += 2;
		}

		//Opcode 5 is jump-if-true: if the first parameter is non-zero, it sets the instruction pointer to the value from the
		//second parameter. Otherwise, it does nothing.
		else if(op == 5)
		{
			long in1 = data[data[i+1]]; //input 1
			if(p1mode) in1 = data[i+1];

			long in2 = data[data[i+2]]; //input 2
			if(p2mode) in2 = data[i+2];

			if(in1 != 0)
				i = in2;
			else
			 	i += 3;
		}

		//Opcode 6 is jump-if-false: if the first parameter is zero, it sets the instruction pointer to the value from the
		//second parameter. Otherwise, it does nothing.
		else if(op == 6)
		{
			long in1 = data[data[i+1]]; //input 1
			if(p1mode) in1 = data[i+1];

			long in2 = data[data[i+2]]; //input 2
			if(p2mode) in2 = data[i+2];

			if(in1 == 0)
				i = in2;
			else
				i += 3;
		}

		//Opcode 7 is less than: if the first parameter is less than the second parameter, it stores 1 in the position given
		//by the third parameter. Otherwise, it stores 0.
		else if(op == 7)
		{
			long in1 = data[data[i+1]]; //input 1
			if(p1mode) in1 = data[i+1];

			long in2 = data[data[i+2]]; //input 2
			if(p2mode) in2 = data[i+2];

			//long in3 = data[data[i+3]]; //input 3
			//if(p3mode) in3 = data[i+3];
			long in3 = data[i+3];

			if(in1 < in2)
				data[in3] = 1;
			else
				data[in3] = 0;
			i += 4;
		}

		//Opcode 8 is equals: if the first parameter is equal to the second parameter, it stores 1 in the position given by
		//the third parameter. Otherwise, it stores 0.
		else if(op == 8)
		{
			long in1 = data[data[i+1]]; //input 1
			if(p1mode) in1 = data[i+1];

			long in2 = data[data[i+2]]; //input 2
			if(p2mode) in2 = data[i+2];

			//long in3 = data[data[i+3]]; //input 3
			//if(p3mode) in3 = data[i+3];
			long in3 = data[i+3];

			if(in1 == in2)
				data[in3] = 1;
			else
				data[in3] = 0;
			i += 4;
		}
	}

	cout << "PART1 answer = " << answer1 << endl;
}

int main()
{
	part1();
	return 0;
}
