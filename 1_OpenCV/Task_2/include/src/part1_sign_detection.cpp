#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/core/hal/interface.h>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <vector>

using namespace std;
using namespace cv;

Mat img, sum, imgGrey, Blur, Canny, imgResize, thres, edge, dc;
int t, i, n;
vector<vector<Point>> contours;
vector<Vec4i> hierarchy;
vector<vector<Point>> conpoly;
vector<Point> point;

void drawpoint(vector<Point2f> point, Scalar color, Mat img) {
  for (i = 0; i < point.size(); i++) {
    circle(img, point[i], 3, color, FILLED);
  }
}

vector<Point2f> getContours(Mat image) {

  vector<vector<Point>> contours;
  vector<Vec4i> hierarchy;

  findContours(image, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
  vector<vector<Point>> conPoly(contours.size());
  vector<Rect> boundRect(contours.size());
  vector<Point2f> target;

  for (int i = 0; i < contours.size(); i++) {
    int area = contourArea(contours[i]);
    // cout << area << endl;

    if (area > 1000) {
      float peri = arcLength(contours[i], true);
      approxPolyDP(contours[i], conPoly[i], 0.02 * peri, true);

      if (conPoly[i].size() == 4) {
        target = {conPoly[i][0], conPoly[i][1], conPoly[i][2], conPoly[i][3]};
      }
    }
  }
  return target;
}
int main() {
  Mat img, imgHSV, Blur, Canny, imgResize, thres, edge, mask, mask1;
  vector<Point2f> inipointBlue;
  vector<Point2f> inipointGreen;
  vector<Point2f> dstpointB(4);
  vector<Point2f> dstpointG(4);
  vector<vector<Point>> contours1;

  dstpointB[0] = Point2f(0, 0);
  dstpointB[1] = Point2f(0, 100);
  dstpointB[2] = Point2f(200, 100);
  dstpointB[3] = Point2f(200, 0);

  dstpointG[0] = Point2f(0, 0);
  dstpointG[1] = Point2f(0, 100);
  dstpointG[2] = Point2f(200, 100);
  dstpointG[3] = Point2f(200, 0);
  // dstpointB[1] = Point2f(0, 0);
  // dstpointB[2] = Point2f(0, 100);
  // dstpointB[3] = Point2f(200, 100);
  // dstpointB[0] = Point2f(200, 0);
  // dstpointG[1] = Point2f(0, 0);
  // dstpointG[2]= Point2f(0, 100);
  // dstpointG[3] = Point2f(200, 100);
  // dstpointG[0] = Point2f(200, 0);
  // 读取图像
  img = imread(
      "//home/skadeee/code/test/Homework/1_OpenCV/Task_2/images/test3.png");

  // 判断图像是否读取成功
  if (img.empty()) {
    cout << "请确认图像文件名称是否正确" << endl;
    return -1;
  }

  cvtColor(img, imgHSV, COLOR_BGR2HSV);
  // GaussianBlur(imgGrey, Blur, Size(5, 5), 1, 1);
  // threshold(imgGrey, thres, 170, 255, THRESH_BINARY);

  // 识别蓝色广告牌
  inRange(imgHSV, Scalar(90, 80, 50), Scalar(135, 255, 255), mask);
  inipointBlue = getContours(mask);
  drawpoint(inipointBlue, Scalar(0, 0, 255), img);
  Mat rotation, imgwarp;
  rotation = getPerspectiveTransform(inipointBlue, dstpointB);
  warpPerspective(img, imgwarp, rotation, Size(200, 100));

  // 识别绿色广告牌
  inRange(imgHSV, Scalar(80, 80, 50), Scalar(85, 255, 255), mask1);
  inipointGreen = getContours(mask1);
  drawpoint(inipointGreen, Scalar(0, 0, 255), img);
  Mat rotation1, imgwarp1;
  rotation1 = getPerspectiveTransform(inipointGreen, dstpointG);
  warpPerspective(img, imgwarp1, rotation1, Size(200, 100));

  // 显示图像
  imshow("test", img);
  // imshow("canny",edge);
  imshow("mask",mask1);
  imshow("test_grey", imgHSV);
  imshow("warpB", imgwarp);
  imshow("warpG", imgwarp1);

  //   imshow("test_Blur", Blur);
  // imshow("test_thres", thres);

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