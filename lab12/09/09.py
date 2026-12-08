from point import Point
from rectangle import Rectangle


def area(self):
    return abs((self.p2.x - self.p1.x) * (self.p2.y - self.p1.y))


r = Rectangle(Point(0, 4), Point(3, 0))
Rectangle.area = area
print(r.area())