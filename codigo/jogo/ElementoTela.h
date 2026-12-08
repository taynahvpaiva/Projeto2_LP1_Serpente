#pragma once

#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

class ElementoTela {
protected:
    Rect area;

public:
    ElementoTela() : area(0, 0, 0, 0) {}

    virtual ~ElementoTela() {}

    virtual void desenhar(Mat& quadro) = 0;

    void setPosicao(int x, int y) {
        area.x = x;
        area.y = y;
    }

    Rect getArea() const {
        return area;
    }
};
