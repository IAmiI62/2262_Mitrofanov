from abc import ABC, abstractmethod


class Progression(ABC):
    def __init__(self, first_val: int = 0):
        self.first_val = first_val
        self.current = first_val

    def first(self) -> int:
        self.current = self.first_val
        return self.current

    @abstractmethod
    def next(self) -> int:
        pass


class ArithmeticProgression(Progression):
    def __init__(self, first_val: int, step: int):
        super().__init__(first_val)
        self.step = step

    def next(self) -> int:
        self.current += self.step
        return self.current


class GeometricProgression(Progression):
    def __init__(self, first_val: int, ratio: int):
        super().__init__(first_val)
        self.ratio = ratio

    def next(self) -> int:
        self.current *= self.ratio
        return self.current


class FibonacciProgression(Progression):
    def __init__(self, first_val: int, second_val: int):
        super().__init__(first_val)
        self.second_val = second_val
        self.prev = second_val - first_val

    def first(self) -> int:
        self.current = self.first_val
        self.prev = self.second_val - self.first_val
        return self.current

    def next(self) -> int:
        next_val = self.prev + self.current
        self.prev = self.current
        self.current = next_val
        return self.current


def main():
    p = [
        ArithmeticProgression(1, 2),
        GeometricProgression(1, 2),
        FibonacciProgression(1, 1),
    ]

    for _ in range(3):
        for x in p:
            row = [str(x.first())]
            for _ in range(10):
                row.append(str(x.next()))
            print(" ".join(row))


if __name__ == "__main__":
    main()
