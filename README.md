# Project1

## 项目说明

本项目包含两个可执行文件：`problem1.exe` 和 `problem2.exe`，分别对应第一题和第二题。

## 使用方法

### 1. 编码模式 (encode)

- 运行 `problem1.exe` 或 `problem2.exe`
- 输入 `encode` 选择编码模式
- 系统会随机生成一个颜色，并显示其占用的位数
- 按任意键后，程序会生成一张编码后的图片，并存储在 `asset/test1.jpg` 中
- 此功能模拟了拍摄过程，生成的图片可用于后续的解码测试

### 2. 解码模式 (decode)

- 运行 `problem1.exe` 或 `problem2.exe`
- 输入 `decode` 选择解码模式
- 程序会自动检测 `asset` 目录下的第一张图片文件
- 对图片进行解码，并显示解码后的颜色位数

## 注意事项

- **模拟拍摄**：使用 `encode` 生成的 `test1.jpg` 可以直接用于 `decode` 测试，无需实际拍摄
- **实际拍摄**：如果需要使用实际拍摄的图片，请确保拍摄的图片是 `asset` 目录下的第一张图片文件
- **文件格式**：程序支持的图片格式包括：.jpg, .jpeg, .png, .bmp, .gif, .tiff, .webp
- **非图片文件**：在 `asset` 目录中放置非图片文件不会影响程序的正常运行

## 对应关系

- `problem1.exe` 对应第一题（pattern1），使用黑白两种颜色
- `problem2.exe` 对应第二题（pattern2），使用八种颜色

