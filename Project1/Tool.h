#pragma once
#include<opencv2/opencv.hpp>
#include<cmath>
//#define pattern1
#define DEBUG
using namespace cv;



float calculateLike(Scalar test, Scalar pattern);
void send(int msg);
int receive();


// 问题（1）的
namespace problem1 {
	const Scalar BWcolor[2] = {
		Scalar(255,255,255),
		Scalar(0,0,0)
	};
	Scalar encode(int msg);
	int decode(Scalar color);
}

namespace problem2 {
	const Scalar Allcolor[8] = {
		Scalar(0,0,0),
		Scalar(255,255,255),
		Scalar(255,0,0),
		Scalar(0,0,255),
		Scalar(0,255,0),
		Scalar(255,0,255),
		Scalar(0,255,255),
		Scalar(255,255,0),
	};

	Scalar encode(int msg);
	int decode(Scalar color);
}

