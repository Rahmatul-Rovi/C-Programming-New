#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

const int MOD = 998244353;

struct Point {
    int x, y;
};

int cross(const Point &O, const Point &A, const Point &B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

bool in_circle(const Point &a, const Point &b, const Point &c, const Point &p) {
    int ax = a.x - p.x, ay = a.y - p.y;
    int bx = b.x - p.x, by = b.y - p.y;
    int cx = c.x - p.x, cy = c.y - p.y;

    int det = (ax * ax + ay * ay) * (bx * cy - by * cx) -
              (bx * bx + by * by) * (ax * cy - ay * cx) +
              (cx * cx + cy * cy) * (ax * by - ay * bx);

    return det > 0;
}

int solve(const std::vector<Point>& points, int n) {
    if (n == 4) return 1; // Base case

    int count = 0;
    for (int i = 2; i < n; ++i) {
        if (in_circle(points[0], points[1], points[i], points[i])) {
            bool valid = true;
            for (int j = 2; j < n; ++j) {
                if (j != i && !in_circle(points[0], points[1], points[i], points[j])) {
                    valid = false;
                    break;
                }
            }
            if (valid) count++;
        }
    }

    return count % MOD;
}

int main() {
    int t;
    std::cin >> t;

    while (t--) {
        int n;
        std::cin >> n;

        std::vector<Point> points(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> points[i].x >> points[i].y;
        }

        std::cout << solve(points, n) << std::endl;
    }

    return 0;
}
