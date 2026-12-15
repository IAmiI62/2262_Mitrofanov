import sys

class Box:
    count = 0

    def __init__(self, length: float, width: float, height: float):
        self.length = length
        self.width = width
        self.height = height
        Box.count += 1

    def volume(self) -> float:
        return self.length * self.width * self.height

    def surface(self) -> float:
        return 2 * (
            self.length * self.width
            + self.length * self.height
            + self.width * self.height
        )

    def print_info(self) -> None:
        print(f"length = {self.length}, width = {self.width}, height = {self.height}")

    def addr(self) -> None:
        print(f"object {hex(id(self))}")
        print(f"length {hex(id(self.length))}")
        print(f"width  {hex(id(self.width))}")
        print(f"height {hex(id(self.height))}")
        print(f"count  {hex(id(Box.count))}")
        print("----------------")


class ExtBox(Box):
    def __init__(self, length: float, width: float, height: float, thickness: float):
        super().__init__(length, width, height)
        self.thickness = thickness

    def volume(self) -> float:
        return (
            (self.length - 2 * self.thickness)
            * (self.width - 2 * self.thickness)
            * (self.height - 2 * self.thickness)
        )

    def addr(self) -> None:
        super().addr()
        print(f"&thick = {hex(id(self.thickness))}")

    def print_info(self) -> None:
        super().print_info()
        print(f"thick = {self.thickness}")


class Contents:
    def __init__(self, price: float, fragility: bool):
        self.price = price
        self.fragility = fragility

    def delivery_price(self) -> float:
        return self.price * (0.15 if self.fragility else 0.05)

    def addr(self) -> None:
        print(f"object {hex(id(self))}")
        print(f"price     {hex(id(self.price))}")
        print(f"fragility {hex(id(self.fragility))}")
        print("----------------")


class Package(ExtBox, Contents):
    def __init__(
        self,
        length: float,
        width: float,
        height: float,
        thickness: float,
        price: float,
        fragility: bool,
    ):
        ExtBox.__init__(self, length, width, height, thickness)
        Contents.__init__(self, price, fragility)

    def delivery_price(self) -> float:
        return Contents.delivery_price(self) + Box.volume(self) * 0.5

    def addr(self) -> None:
        print(f"=== package object {hex(id(self))} ===")
        ExtBox.addr(self)
        Contents.addr(self)


if __name__ == "__main__":
    p = Package(12, 10, 6, 2, 2500.0, False)

    print(f"Package size (sys.getsizeof): {sys.getsizeof(p)} bytes")
    print(f"Package __dict__ size:        {sys.getsizeof(p.__dict__)} bytes\n")

    p.addr()
    print("Inner volume:", p.volume())
    print("Delivery price:", p.delivery_price())

    b_ref = p
    eb_ref = p
    c_ref = p

    print("\nReferences addresses:")
    print("p      address:", hex(id(p)))
    print("b_ref  address:", hex(id(b_ref)))
    print("eb_ref address:", hex(id(eb_ref)))
    print("c_ref  address:", hex(id(c_ref)))
    print("\nMRO:", Package.__mro__)
