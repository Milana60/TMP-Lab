#pragma once

#ifdef GEOMETRY_EXPORTS
#define GEOMETRY_API __declspec(dllexport)
#else
#define GEOMETRY_API __declspec(dllimport)
#endif

extern "C" {
    GEOMETRY_API double rectangle_area(double width, double height);
    GEOMETRY_API double circle_area(double radius);
}