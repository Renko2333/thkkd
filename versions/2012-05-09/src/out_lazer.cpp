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

double get_distance(double x, double y, double x1, double y1, double x2, double y2)
{
    double dx = x2 - x1;
    double dy = y2 - y1;
    double a = dx * dx + dy * dy;
    double b = dx * (x1 - x) + dy * (y1 - y);
    double t = -b / a;
    if (t < 0.0)
        t = 0.0;
    else if (t > 1.0)
        t = 1.0;
    double tx = x1 + dx * t;
    double ty = y1 + dy * t;
    double distance = sqrt((x - tx) * (x - tx) + (y - ty) * (y - ty));
    return distance;
}

double question_point_and_circle(pt_t a, pt_t b, double radius)
{
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    if (dx * dx + dy * dy < radius * radius)
        return 1.0;
    else
        return 0.0;
}

double get_sita(pt_t originPoint, pt_t firstPoint, pt_t secondPoint)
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

int hitjudge_square_and_circle(pt_t corners[4], pt_t center, double radius)
{
    int i;
    double x = center.x, y = center.y;
    double theta, theta2;
    for (i = 0; i < 4; i++) {
        if (question_point_and_circle(corners[i], center, radius) == 1.0)
            return 1;
    }
    theta = get_sita(corners[0], corners[1], center);
    theta2 = get_sita(corners[2], corners[3], center);
    if (0.0 <= theta && theta <= PI/2 &&
        0.0 <= theta2 && theta2 <= PI/2)
        return 1;
    for (i = 0; i < 4; i++) {
        if (get_distance(center.x, center.y, corners[i].x, corners[i].y,
                                 corners[(i + 1) % 4].x, corners[(i + 1) % 4].y) < radius)
            return 1;
    }
    return 0;
}
