from point import Point
from rectangle import Rectangle
from segment import Segment

s = Segment(Point(0, 0), Point(6, 8))
print(s, s.length())

r = Rectangle(Point(0, 4), Point(3, 0))
print(r, type(r).__name__)

r.__class__ = Segment
print(r, type(r).__name__)
print(r.length())