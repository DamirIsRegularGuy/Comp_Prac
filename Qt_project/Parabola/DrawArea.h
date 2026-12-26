#ifndef DRAWAREA_H
#define DRAWAREA_H

#include <QWidget>
#include <vector>
#include <QMouseEvent>
#include <QPainter>
#include "R2Graph.h"

class DrawArea : public QWidget
{
    Q_OBJECT
public:
    double xmin;
    double xmax;
    double ymin;
    double ymax;
    std::vector<R2Point> points;

    QPointF mapToPixels(const R2Point& t) const {
        int w = width();
        int h = height();
        double x = (t.x - xmin)/(xmax - xmin)*w;
        double y = (ymax - t.y)/(ymax - ymin)*h;
        return QPointF(x, y);
    }

    R2Point mapFromPixels(const QPointF& p){
        int w = width();
        int h = height();

        if (w==0 || h==0) return R2Point(0.,0.);
        return R2Point(xmin + (p.x()/double(w))*(xmax-xmin), ymax - (p.y()/double(h))*(ymax-ymin));
    }

    explicit DrawArea(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent*);
    void resizeEvent(QResizeEvent*);
    void mousePressEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mouseMoveEvent(QMouseEvent*);
    void drawCoordSystem(QPainter* painter);
    void onDraw();
    void onClear();
    void changeCoordinates();
    void drawPoints(QPainter* painter);

signals:

};

#endif // DRAWAREA_H
