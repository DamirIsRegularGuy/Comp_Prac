//
// TriangleTasks.cpp
//
// Реализация трёх задач по треугольнику ABC поверх R2Graph.
//
#include "TriangleTasks.h"

// ---------------------------------------------------------------------
// 1) Центр и радиус описанной окружности
// ---------------------------------------------------------------------
bool triangleCircumcircle(
    const R2Point& A, const R2Point& B, const R2Point& C,
    R2Point& center, double& radius
) {
    if (R2Point::area(A, B, C) <= R2GRAPH_EPSILON)
        return false; // Вырожденный (коллинеарный) треугольник

    // Центр описанной окружности равноудалён от A, B, C, значит лежит
    // на серединных перпендикулярах к сторонам AB и BC. Пересекаем их.
    R2Point midAB = (A + B) * 0.5;
    R2Vector dirAB = (B - A).normal();
    R2Point midBC = (B + C) * 0.5;
    R2Vector dirBC = (C - B).normal();

    if (!intersectStraightLines(midAB, dirAB, midBC, dirBC, center))
        return false;

    radius = center.distance(A);
    return true;
}

// ---------------------------------------------------------------------
// 2) Точка пересечения высот
// ---------------------------------------------------------------------
bool triangleOrthocenter(
    const R2Point& A, const R2Point& B, const R2Point& C,
    R2Point& H
) {
    if (R2Point::area(A, B, C) <= R2GRAPH_EPSILON)
        return false; // Вырожденный (коллинеарный) треугольник

    // Высота из A проходит через A перпендикулярно BC;
    // высота из B проходит через B перпендикулярно AC.
    R2Vector altA = (C - B).normal();
    R2Vector altB = (A - C).normal();

    return intersectStraightLines(A, altA, B, altB, H);
}

// ---------------------------------------------------------------------
// 3) Точка Жергона
// ---------------------------------------------------------------------
bool triangleGergonnePoint(
    const R2Point& A, const R2Point& B, const R2Point& C,
    R2Point& G
) {
    if (R2Point::area(A, B, C) <= R2GRAPH_EPSILON)
        return false; // Вырожденный (коллинеарный) треугольник

    double a = B.distance(C); // сторона, противолежащая A
    double b = C.distance(A); // сторона, противолежащая B
    double c = A.distance(B); // сторона, противолежащая C
    double s = (a + b + c) * 0.5;

    // Расстояния от вершин до точек касания вписанной окружности
    // (для невырожденного треугольника всегда положительны).
    double saDist = s - a;
    double sbDist = s - b;
    double scDist = s - c;
    if (saDist <= R2GRAPH_EPSILON || sbDist <= R2GRAPH_EPSILON ||
        scDist <= R2GRAPH_EPSILON)
        return false;

    // Точка касания на BC: BX = s - b
    R2Point X = B + (sbDist / a) * (C - B);
    // Точка касания на CA: CY = s - c
    R2Point Y = C + (scDist / b) * (A - C);

    // Точка Жаргона — пересечение чевиан AX и BY
    return intersectStraightLines(A, (X - A), B, (Y - B), G);
}
