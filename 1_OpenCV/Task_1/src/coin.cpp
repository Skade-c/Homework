#include <iostream>
#include <opencv2/core/cvdef.h>
#include <opencv2/core/fast_math.hpp>
#include <opencv2/core/hal/interface.h>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/videoio.hpp>
#include <string>
#include <vector>

using namespace std;
using namespace cv;

int main() {
  Mat img, imgGrey, blur, Canny, ero, thres, thres2, edge, edge2, struct1, dia,
      struct2;
  int t, i, n;
  vector<vector<Point>> contours;
  vector<Vec4i> hierarchy;
  vector<Vec3f> circles;

  img = imread(
      "/home/skadeee/code/test/Homework/1_OpenCV/Task_1/input/coins.png");
  struct1 = getStructuringElement(2, Size(3, 3));
  //   struct2 = getStructuringElement(0, Size(3, 3));

  // 转化灰度，二值化
  cvtColor(img, imgGrey, COLOR_BGR2GRAY);
  //   cv::blur(imgGrey,blur,Size(7,7));
  GaussianBlur(imgGrey, blur, Size(3, 3), 7, 7);
  //   threshold(blur, thres, 140, 255, THRESH_BINARY);
  adaptiveThreshold(blur, thres, 255, ADAPTIVE_THRESH_GAUSSIAN_C,
                    THRESH_BINARY_INV, 7, 2);

  // 开运算
  //   dilate(thres, dia, struct2);
  erode(thres, ero, struct1, Point(-1, -1), 1);

  // 绘制轮廓
  cv::HoughCircles(ero, circles, cv::HOUGH_GRADIENT, 1, 70, 40, 20, 28, 67);
  for (i = 0; i < circles.size(); i++) {
    Point center(cvRound(circles[i][0]), cvRound(circles[i][1]));
    if (sum(blur(Rect(center - Point(11, 11), Size(21, 21))))[0] < 15000) {
      continue;
    }
    int radius = cvRound(circles[i][2]);
    circle(img, center, radius, Scalar(0, 255, 255), 2);
  }

  imshow("img", img);
  imshow("blur", blur);
  imshow("thres", thres);
  //   imshow("canny", Canny);
  //   imshow("thres2", thres2);
  imshow("erode", ero);
  // imshow("dia",dia);

  // 按下 q 或 Q 退出
  while (true) {
    int key = waitKey(1);
    if (key == 'q' || key == 'Q') {
      break;
    }
  }

  // 关闭所有窗口
  destroyAllWindows();

  return 0;
}