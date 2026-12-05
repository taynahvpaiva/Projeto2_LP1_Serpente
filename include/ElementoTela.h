#pragma once

#include <opencv2/opencv.hpp>

using namespace std;

class ElementoTela {
protected:
    cv::Rect area;

public:
    ElementoTela() : area(0, 0, 0, 0) {}

    virtual ~ElementoTela() {}

    virtual void desenhar(cv::Mat& quadro) = 0;

    void setPosicao(int x, int y) {
        area.x = x;
        area.y = y;
    }

    cv::Rect getArea() const {
        return area;
    }
};
