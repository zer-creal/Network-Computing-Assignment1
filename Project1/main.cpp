#include "Tool.h"
#include <iostream>
#include <random>
#include <chrono>
#include <string>

using namespace cv;

int main()
{
#ifdef pattern1
    std::string problem = "problem1";
#else
    std::string problem = "problem2";
#endif // pattern1

    std::cout << "=============================================================================================================" << std::endl
              << "                                        Test  " + problem << std::endl;
    std::cout << "=============================================================================================================" << std::endl;
    
    // 以系统时钟作为种子进行随机化
    unsigned int seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 rng(seed);

#ifdef pattern1
    std::uniform_int_distribution<int> dist(0, 1);
#else
    std::uniform_int_distribution<int> dist(0, 7);
#endif // pattern1

    std::cout << "Choose a pattern (encode & decode): " << std::endl;
    std::string input;
    std::cin >> input;
    
    if (input == "encode") {
        std::cout << "We will randomly generate a color for you" << std::endl;
        int random_int = dist(rng);
        std::cout << "The number of bits occupied by this color is: " << random_int << std::endl << std::endl;
        system("pause");
        send(random_int);
    }
    else if (input == "decode") {
        int resbit = receive();
        if (resbit == -1) {
            std::cout << "Error: Failed to read image or no image found." << std::endl;
        } else {
            std::cout << "The bit of this color: " << resbit << std::endl;
        }
    }
    else {
        std::cout << "Error: Invalid input! Please enter 'encode' or 'decode'." << std::endl;
    }

    return 0;
}