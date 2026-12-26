//
// TriangleTasks.h
//
// Три задачи по треугольнику ABC, построенные поверх R2Graph
// (сама библиотека R2Graph.h / R2Graph.cpp не изменяется):
//   1) центр и радиус описанной окружности;
//   2) точка пересечения высот (ортоцентр);
//   3) точка Жаргона.
//
#ifndef TRIANGLE_TASKS_H
#define TRIANGLE_TASKS_H

#include "R2Graph.h"

// Центр и радиус окружности, описанной вокруг треугольника ABC.
// Возвращает false, если A, B, C лежат на одной прямой (треугольник вырожден).
bool triangleCircumcircle(
    const R2Point& A, const R2Point& B, const R2Point& C,
    R2Point& center, double& radius
);

// Точка пересечения высот треугольника ABC (ортоцентр).
// Возвращает false, если A, B, C лежат на одной прямой (треугольник вырожден).
bool triangleOrthocenter(
    const R2Point& A, const R2Point& B, const R2Point& C,
    R2Point& H
);

// Точка Жаргона треугольника ABC: точка пересечения чевиан,
// соединяющих каждую вершину с точкой касания вписанной окружности
// на противоположной стороне.
// Возвращает false, если A, B, C лежат на одной прямой (треугольник вырожден).
bool triangleGergonnePoint(
    const R2Point& A, const R2Point& B, const R2Point& C,
    R2Point& G
);

#endif
