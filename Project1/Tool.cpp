#include"Tool.h"

float calculateLike(Scalar test, Scalar pattern) {
    float res = 0;
    for (int i = 0; i < 3; i++) {
        float diff = test[i] - pattern[i];
        res += diff * diff; // 避免平方根计算，因为只需要比较大小
    }
    return res;
}

Mat cutCenter(Mat src, int width, int height) {
    int x = (src.cols - width) / 2;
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

        return Blike > Wlike ? 0 : 1;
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

    // 模式转换 -- 是否定义pattern1
#ifdef pattern1
    color = problem1::encode(msg);
#else
    color = problem2::encode(msg);
#endif // pattern1

    Mat img(540, 540, CV_8UC3, color);

    imshow("send", img);
    waitKey(0);
    // 读取测试图像
    imwrite("asset/test1.jpg", img);
}

bool isImage(const std::string& filename) {
    // 使用字符串比较，忽略大小写
    std::string lowerExt = filename;
    std::transform(lowerExt.begin(), lowerExt.end(), lowerExt.begin(), ::tolower);
    
    const std::vector<std::string> imageFormats = {
        ".jpg", ".jpeg", ".png", ".bmp", ".gif", ".tiff", ".webp"
    };
    
    for (const auto& format : imageFormats) {
        if (lowerExt == format) {
            return true;
        }
    }
    return false;
}

std::string findFirstImage(const std::string& dirPath) {
    try {
        for (const auto& entry : std::filesystem::directory_iterator(dirPath)) {
            if (!entry.is_regular_file()) continue;
            
            std::string ext = entry.path().extension().string();
            if (isImage(ext)) {
                return entry.path().filename().string();
            }
        }
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Error accessing directory: " << e.what() << std::endl;
    }
    return "";
}

int receive() {
    // 获取图片文件名字
    std::string file = findFirstImage("asset");
    if (file.empty()) {
        std::cerr << "Error: No image file found in asset directory." << std::endl;
        return -1;
    }

    std::string imagePath = "asset/" + file;
    Mat img = imread(imagePath);
    if (img.empty()) {
        std::cerr << "Error: Failed to read image: " << imagePath << std::endl;
        return -1;
    }
    
    // 确保图像尺寸足够大
    if (img.rows < 20 || img.cols < 20) {
        std::cerr << "Error: Image too small. Need at least 20x20 pixels." << std::endl;
        return -1;
    }
    
    img = cutCenter(img, 20, 20);
    Scalar color = img.at<Vec3b>(img.rows / 2, img.cols / 2);

#ifdef pattern1
    return problem1::decode(color);
#else 
    return problem2::decode(color);
#endif
}