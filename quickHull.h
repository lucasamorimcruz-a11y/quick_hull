#ifndef QUICK_HULL_H
#define QUICK_HULL_H
#include <bits/stdc++.h>
using namespace std;

struct point
{
    int x;
    int y;
};

point find_furthest_point_from_line(vector<point> &points, point p1, point p2)
{
    int maxd = -1;
    point furthest;
    for (point p : points)
    {
        int dis = abs((p2.y - p1.y) * (p.x - p1.x) - (p2.x - p1.x) * (p.y - p1.y));
        if (dis > maxd){
            maxd = dis;
            furthest = p;
        }
    }
    return furthest;
}
void find_hull (point p1, point p2, vector<point>& points, vector<point>& hull){
    if (points.empty()) return;
    point furthest = find_furthest_point_from_line(points, p1, p2);
    hull.push_back (furthest);
    vector<point> left_points, right_points;
    for (auto point : points){
        int first_side = (furthest.x - p1.x) * (point.y - p1.y) - (furthest.y - p1.y) * (point.x - p1.x);
        if (first_side > 0) left_points.push_back(point);
        int second_side = (p2.x - furthest.x) * (point.y - furthest.y) - (p2.y - furthest.y) * (point.x - furthest.x);
        if (second_side > 0) right_points.push_back(point);
    }
    find_hull (p1, furthest, left_points, hull);
    find_hull (furthest, p2, right_points, hull);

}

vector<point> quick_hull(vector<point>& list_of_points)
{
    if (list_of_points.size() < 3) return list_of_points;
    vector<point> hull,  upper_points, lower_points;
    point smallest_left = list_of_points[0];
    point biggest_right = list_of_points[0];
    for (auto point : list_of_points)
    {
        if (point.x < smallest_left.x) smallest_left = point;
        if (point.x > biggest_right.x) biggest_right = point;
    }
    hull.push_back (smallest_left);
    for (auto point : list_of_points)
    {
        int side = (biggest_right.x - smallest_left.x) * (point.y - smallest_left.y) - 
            (biggest_right.y - smallest_left.y) * (point.x - smallest_left.x);
        if (side > 0) upper_points.push_back(point);
        if (side < 0) lower_points.push_back(point); 
    }
    find_hull (smallest_left, biggest_right, upper_points, hull);
    hull.push_back(biggest_right);
    find_hull (biggest_right, smallest_left, lower_points, hull);
    return hull;
}

int main(){
    vector<point> list_of_points { {0,3}, {2,4}, {1, 1}, {2, 2}, {4, 4}, {0, 0}, {1, 2}, {3, 1}, {3, 3}};
    vector<point> hull = quick_hull (list_of_points);
    for (auto p : hull) {
        cout << "|||||||        " << p.x << " & " << p.y << "        |||||||" << '\n';
    }
    return 0;
}
#endif QUICK_HULL_H