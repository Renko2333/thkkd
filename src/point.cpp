#include "../include/GV.h"

struct Vector2_t {
    double x, y;
};

void Vector2Diff(Vector2_t *result, const Vector2_t *a, const Vector2_t *b)
{
    result->x = a->x - b->x;
    result->y = a->y - b->y;
}

double Vector2InnerProduct(const Vector2_t *a, const Vector2_t *b)
{
    return a->x * b->x + a->y * b->y;
}

double Vector2OuterProduct(const Vector2_t *a, const Vector2_t *b)
{
    return a->x * b->y - a->y * b->x;
}

double pointSegmentDistance(double x, double y, double x1, double y1, double x2, double y2)
{
    double dx = x2 - x1;
    double dy = y2 - y1;
    double a = dx * dx + dy * dy;
    double b = (x1 - x) * dx + (y1 - y) * dy;
    double t = -b / a;
    if (t < 0.0)
        t = 0.0;
    else if (t > 1.0)
        t = 1.0;
    double tx = dx * t + x1;
    double ty = dy * t + y1;
    double distance = sqrt((x - tx) * (x - tx) + (y - ty) * (y - ty));
    return distance;
}

double pointWithinRadius(pt_t a, pt_t b, double radius)
{
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    if (dx * dx + dy * dy < radius * radius)
        return 1.0;
    else
        return 0.0;
}

double directedAngle(pt_t originPoint, pt_t firstPoint, pt_t secondPoint)
{
    Vector2_t origin, first, second;
    Vector2_t vA, vB;
    origin.x = originPoint.x;
    origin.y = originPoint.y;
    first.x = firstPoint.x;
    first.y = firstPoint.y;
    second.x = secondPoint.x;
    second.y = secondPoint.y;
    Vector2Diff(&vA, &first, &origin);
    Vector2Diff(&vB, &second, &origin);
    double crossZ = Vector2OuterProduct(&vA, &vB);
    double dotValue = Vector2InnerProduct(&vA, &vB);
    double theta = atan2(crossZ, dotValue);
    return theta;
}

int circleIntersectsQuad(pt_t corners[4], pt_t incomingCenter, double radius)
{
    int i;
    double x = incomingCenter.x, y = incomingCenter.y;
    double angle1, angle2;
    for (i = 0; i < 4; i++) {
        if (pointWithinRadius(corners[i], incomingCenter, radius) == 1.0)
            return 1;
    }
    angle1 = directedAngle(corners[0], corners[1], incomingCenter);
    angle2 = directedAngle(corners[2], corners[3], incomingCenter);
    if (0.0 <= angle1 && angle1 <= PI/2 &&
        0.0 <= angle2 && angle2 <= PI/2)
        return 1;
    for (i = 0; i < 4; i++) {
        if (pointSegmentDistance(incomingCenter.x, incomingCenter.y, corners[i].x, corners[i].y,
                                 corners[(i + 1) % 4].x, corners[(i + 1) % 4].y) < radius)
            return 1;
    }
    return 0;
}
