#include <iostream>
#include <cmath>
#include "R3Graph.h"

using namespace std;
using namespace R3Graph;

R3Vector radiusVector(double lat, double lon);

double EARTH_RADIUS = 6378000.0;
const double PI = 3.14159265358979323846;

int main(){
    while(true){
        double mlat, mlon, lat, lon;
        cout << "Enter center of the map(mlat, mlon) and a point(x, y):" << endl;
        cin >> mlat >> mlon >> lat >> lon;
        if(!cin.good()) break;

        R3Vector v0 = radiusVector(mlat, mlon);

        double d = sqrt(lat*lat + lon*lon);

        double angel = d/EARTH_RADIUS;

        double dist = atan2(lat, lon);

        double phi = mlon * PI / 180.0;
        double theta = mlat * PI / 180.0;

        R3Vector north(-sin(theta) * cos(phi), -sin(theta) * sin(phi),cos(theta));
        R3Vector east(-sin(phi),cos(phi),0);

        R3Vector v2 = cos(dist) * north + sin(dist) * east;

        R3Vector v3 = cos(angel) * v0 + sin(angel) * v2;

        cout << v3 << endl;

        double resultLat = asin(v3.z) * 180.0 / PI;
        double resultLon = atan2(v3.y, v3.x) * 180.0 / PI;

        cout << "lat = " << resultLat << endl;
        cout << "lon = " << resultLon << endl;
    }
}

R3Vector radiusVector(double lat, double lon) {
    double phi = lon*PI/180.;   // Convert to radians
    double theta = lat*PI/180.;
    
    // Rotate ex around ez by angle phi: v0 = (cos(phi), sin(phi), 0.)
    // Rotate v0 in meridional plane by angle theta:
    // v1 = (cos(phi)*cos(theta), sin(phi)*cos(theta), sin(theta))
    double cosTheta = cos(theta);
    return R3Vector(cos(phi)*cosTheta, sin(phi)*cosTheta, sin(theta));
}