#include <iostream>
#include <iomanip>
#include "TriangleTasks.h"

int main() {
    std::cout << std::fixed << std::setprecision(6);

    // Test 1: right triangle 3-4-5 with legs along axes
    // A=(0,0), B=(4,0), C=(0,3)
    {
        R2Point A(0, 0), B(4, 0), C(0, 3);
        R2Point center; double radius;
        R2Point H;
        R2Point G;

        std::cout << "=== Right triangle 3-4-5 ===\n";
        if (triangleCircumcircle(A, B, C, center, radius)) {
            // For a right triangle the circumcenter is the midpoint of
            // the hypotenuse, radius = hypotenuse/2 = 2.5
            std::cout << "Circumcenter: " << center
                       << " (expected (2, 1.5)), radius=" << radius
                       << " (expected 2.5)\n";
        }
        if (triangleOrthocenter(A, B, C, H)) {
            // For a right triangle the orthocenter is the right-angle vertex
            std::cout << "Orthocenter: " << H << " (expected (0,0))\n";
        }
        if (triangleGergonnePoint(A, B, C, G)) {
            std::cout << "Gergonne point: " << G << "\n";
        }
    }

    // Test 2: equilateral triangle
    {
        R2Point A(0, 0), B(2, 0), C(1, sqrt(3.0));
        R2Point center; double radius;
        R2Point H;
        R2Point G;

        std::cout << "\n=== Equilateral triangle ===\n";
        if (triangleCircumcircle(A, B, C, center, radius)) {
            // Centroid = circumcenter = orthocenter = Gergonne point
            std::cout << "Circumcenter: " << center
                       << " (expected (1, 0.57735))\n";
        }
        if (triangleOrthocenter(A, B, C, H)) {
            std::cout << "Orthocenter: " << H
                       << " (expected same as circumcenter)\n";
        }
        if (triangleGergonnePoint(A, B, C, G)) {
            std::cout << "Gergonne point: " << G
                       << " (expected same as centroid (1, 0.57735))\n";
        }
    }

    // Test 3: scalene triangle - cross-check with independent formulas
    {
        R2Point A(0, 0), B(6, 0), C(2, 4);
        R2Point center; double radius;
        R2Point H;
        R2Point G;

        std::cout << "\n=== Scalene triangle ===\n";
        triangleCircumcircle(A, B, C, center, radius);
        std::cout << "Circumcenter: " << center << ", radius=" << radius << "\n";
        std::cout << "  check |O-A|=" << center.distance(A)
                   << " |O-B|=" << center.distance(B)
                   << " |O-C|=" << center.distance(C) << "\n";

        triangleOrthocenter(A, B, C, H);
        std::cout << "Orthocenter: " << H << "\n";
        // check AH perpendicular to BC, BH perpendicular to AC
        R2Vector AH = H - A, BC = C - B;
        R2Vector BH = H - B, AC = C - A;
        std::cout << "  check AH*BC=" << AH*BC << " (expect ~0)"
                   << " BH*AC=" << BH*AC << " (expect ~0)\n";

        // Euler line check: O, G(centroid), H are collinear
        R2Point centroid = A + ((B - A) + (C - A)) * (1.0/3.0);
        std::cout << "  centroid=" << centroid
                   << " on_line(O,G,H)=" << R2Point::on_line(center, centroid, H) << "\n";

        triangleGergonnePoint(A, B, C, G);
        std::cout << "Gergonne point: " << G << "\n";
        // Cross-check with barycentric formula
        double a = B.distance(C), b = C.distance(A), c = A.distance(B);
        double s = (a+b+c)/2;
        double wA = 1.0/(s-a), wB = 1.0/(s-b), wC = 1.0/(s-c);
        double wsum = wA+wB+wC;
        R2Point Gbary = A*(wA/wsum) + B*(wB/wsum) + C*(wC/wsum);
        std::cout << "  Gergonne (barycentric check): " << Gbary << "\n";
    }

    // Test 4: degenerate (collinear) triangle
    {
        R2Point A(0,0), B(1,1), C(2,2);
        R2Point center; double radius; R2Point H; R2Point G;
        std::cout << "\n=== Degenerate triangle ===\n";
        std::cout << "circumcircle returns: " << triangleCircumcircle(A,B,C,center,radius) << "\n";
        std::cout << "orthocenter returns: " << triangleOrthocenter(A,B,C,H) << "\n";
        std::cout << "gergonne returns: " << triangleGergonnePoint(A,B,C,G) << "\n";
    }

    return 0;
}
