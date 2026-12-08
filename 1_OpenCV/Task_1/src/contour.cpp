#include <iostream>
#include <iterator>
#include <opencv2/core/hal/interface.h>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <vector>

using namespace std;
using namespace cv;

int main() {
  Mat img, imgGrey, Blur, Canny, imgResize, thres, edge, struct1, struct2, dia,
      ero;
  vector<Point2d> sum;
  int t, i, n;
  vector<vector<Point>> contours;
  vector<Vec4i> hierarchy;
  struct1 = getStructuringElement(0, Size(3, 3));
  struct2 = getStructuringElement(0, Size(3, 3));

  // 读取图像
  img = imread(
      "/home/skadeee/code/test/Homework/1_OpenCV/Task_1/input/shapes.png");

  // 判断图像是否读取成功
  if (img.empty()) {
    cout << "请确认图像文件名称是否正确" << endl;
    return -1;
  }

  // 二值化
  cvtColor(img, imgGrey, COLOR_BGR2GRAY);
  //   GaussianBlur(imgGrey, Blur, Size(3, 3), 1, 1);
  //   threshold(Blur, thres, 250, 0, THRESH_TOZERO_INV);
  threshold(imgGrey, thres, 245, 255, THRESH_BINARY_INV);
  // 开运算
  erode(thres, ero, struct1, Point(-1, -1), 2);
  dilate(ero, dia, struct2, Point(-1, -1), 2);
  // 识别边缘
  //   cv::Canny(dia, edge, 100, 200, 3);
  findContours(dia, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

  // 绘制轮廓
  for (t = 0; t < contours.size(); t++) {
    drawContours(img, contours, t, Scalar(0, 0, 255), 2);
    RotatedRect rect = minAreaRect(contours[t]);
    Point2f cpt = rect.center;
    approxPolyDP(contours[t], sum, 0.02 * arcLength(contours[t], true), true);
    circle(img, cpt, 2, Scalar(255, 0, 255), 1);
    // 判断

    if (sum.size() == 3) {
      putText(img, "triangle", cpt, 0, 1, Scalar(255, 255, 0), 2);
    }
    if (sum.size() == 4) {
      putText(img, "rectangle", cpt, 0, 1, Scalar(255, 150, 0), 2);
    }
    if (sum.size() == 5) {
      putText(img, "poly-5", cpt, 0, 1, Scalar(150, 255, 0), 2);
    }
    if (sum.size() == 6) {
      putText(img, "poly-6", cpt, 0, 1, Scalar(150, 255, 150), 2);
    }
    if (sum.size() > 6 || sum.size() <= 2) {
      putText(img, "circle", cpt, 0, 1, Scalar(150, 150, 0), 2);
    }
  }

  // 显示图像
  imshow("test", img);
  imshow("test_grey", imgGrey);
  //   imshow("test_Blur", Blur);
  imshow("test_thres", thres);
  imshow("test_dia", dia);
  //   imshow("test_edge", edge);
  //   imshow("test_Canny", Canny);

  //   持续检测键盘输入
  while (true) {
    int key = waitKey(1);

    // 按下 q 或 Q 退出
    if (key == 'q' || key == 'Q') {
      break;
    }
  }

  // 关闭所有窗口
  destroyAllWindows();

  return 0;
}