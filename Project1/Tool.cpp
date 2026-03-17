#include"Tool.h"

float calculateLike(Scalar test, Scalar pattern) {
	float res = 0;
	for (int i = 0;i < 3;i++) {
		res += sqrt(pow(test[i] - pattern[i], 2));
	}
	return res;
}
Mat cut_center(Mat src, int width, int height) {
	int x = (src.cols - width)/2;
	int y = (src.rows - height) / 2;

	return src(Rect(x, y, width, height));
}


namespace problem1 {
	Scalar encode(int msg)
	{
		return BWcolor[msg];
	}

	int decode(Scalar color) {
		float Wlike = calculateLike(color, BWcolor[0]);
		float Blike = calculateLike(color, BWcolor[1]);

		return Blike > Wlike ? Wlike : Blike;
	}
}

namespace problem2 {
	Scalar encode(int msg)
	{
		return Allcolor[msg];
	}

	int decode(Scalar color) {
		int t = -1;
		float minlike = (float)(1<<30);
		for (int i = 0;i < 8;i++) {
			float temp = calculateLike(color, Allcolor[i]);
			if ( temp < minlike) {
				t = i;
				minlike = temp;
			}
		}
		
		return t;
	}
}


void send(int msg) {
	Scalar color;

// 模式转换 -- 是否注释pattern1（Tool.h第4行）
#ifdef  pattern1
	color = problem1::encode(msg);
#else
	color = problem2::encode(msg);
#endif //  Pattern1

	Mat img(540, 540, CV_8UC3,color);

	imshow("send", img);
	waitKey(0);
}

int receive() {
	Mat img = imread("asset/pink.jpg");
	if (img.empty()) return -1;
	//imshow("pic", img);
	//waitKey(0);

	img = cut_center(img,20,20);
	Scalar color = img.at<Vec3b>(img.rows/2, img.cols/2);

	//imshow("pic", img);
	//waitKey(0);
#ifdef pattern1
	return problem1::decode(color);
#else 
	return problem2::decode(color);
#endif
}