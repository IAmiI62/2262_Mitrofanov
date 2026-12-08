from point import Point


class Rectangle:
    def __init__(self, top_left, bottom_right):
        self.p1 = top_left
        self.p2 = bottom_right

    def __str__(self):
        return f"Rectangle({self.p1}, {self.p2})"


if __name__ == "__main__":
    r = Rectangle(Point(0, 4), Point(3, 0))
    print(r)