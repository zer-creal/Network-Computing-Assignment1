#include"Tool.h"
#include<iostream>
using namespace cv;
int main()
{
	int x;
	x = 3;
	send(x);

	x = receive();
	return 0;
	
}