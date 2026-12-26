#include "DrawArea.h"
#include <QPainter>
#include "mainwindow.h"

DrawArea::DrawArea(QWidget *parent)
    : QWidget{parent},
      xmin(-8.),
      xmax(8.),
      ymin(-6.),
      ymax(6.),
      computed(false),
      a(0.),
      b(0.),
      c(0.)
{
    setMouseTracking(true);
}

void DrawArea::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.fillRect(
        QRect(0, 0, width(), height()),
        QBrush(Qt::lightGray)
    );
    drawCoordSystem(&painter);
    painter.setRenderHints(QPainter::Antialiasing);
    drawPoints(&painter);
}

void DrawArea::drawCoordSystem(QPainter* painter) {
    int w = width();
    int h = height();
    if(w==0 || h==0) return;

    double aspect = double(h)/double(w);
    double dy = (xmax - xmin)*aspect;
    ymin = (-dy/2.);
    ymax = (-ymin);

    QPen grayPen(Qt::gray, 1);
    QPen blackPen(Qt::black, 3);
    painter->setPen(grayPen);
    for (int x = int(xmin); x <= int(xmax); ++x) {
        painter->drawLine(
            mapToPixels(R2Point(x, ymin)),
            mapToPixels(R2Point(x, ymax))
        );
    }
    for (int y = int(ymin); y <= int(ymax); ++y) {
        painter->drawLine(
            mapToPixels(R2Point(xmin, y)),
            mapToPixels(R2Point(xmax, y))
        );
    }

    painter->setPen(blackPen);
    painter->drawLine(
        mapToPixels(R2Point(xmin, 0.)),
        mapToPixels(R2Point(xmax, 0.))
    );
    painter->drawLine(
        mapToPixels(R2Point(0., ymin)),
        mapToPixels(R2Point(0., ymax))
    );
}

void DrawArea::resizeEvent(QResizeEvent*) {
    int w = width();
    int h = height();
    if (w == 0 || h == 0)
        return;
    double aspect = double(h)/double(w);
    double dy = (xmax - xmin)*aspect;
    ymin = (-dy/2.);
    ymax = (-ymin);
}

void DrawArea::onDraw() {
    changeCoordinates();
    // To do
    update();
}

void DrawArea::onClear() {
    points.clear();
    // To do
    update();
}

void DrawArea::changeCoordinates(){
    double x0 = mainWindow->xmin;
    double x1 = mainWindow->xmax;
    if(x0<x1){
        xmin = x0;
        xmax = x1;
    }
}


void DrawArea::mousePressEvent(QMouseEvent*){

}
void DrawArea::mouseReleaseEvent(QMouseEvent* e){
    QPointF p = e->pos();
    R2Point t = mapFromPixels(p);
    points.push_back(t);
    update();
}
void DrawArea::mouseMoveEvent(QMouseEvent*){

}

void DrawArea::drawPoints(QPainter *painter){
    QPen redPen(Qt::red);
    QBrush redBrush(Qt::red);

    //Compute a point rad on pixsel that correspond to 0.1 math

    double r = 0.1;
    QPointF p0 = mapToPixels(R2Point(0.,0.));
    QPointF p1 = mapToPixels(R2Point(r,r));
    double radius = p1.x() - p0.x();


    painter->setPen((redPen));
    painter->setBrush(redBrush);
    for(const auto& t: points){
       QPointF p = mapToPixels(t);
       painter->drawEllipse(p, radius, radius);
    }
}


void DrawArea::copmuterPolynomial(){
    if(points.size() < 3){
        computed = false;
        return;
    }
    a =
}
