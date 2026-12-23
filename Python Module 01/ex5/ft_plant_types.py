class Plant:
    def __init__(self, name: str, height: float, age: int):
        self.name = name
        self._height = height
        self._age = age

    def __repr__(self) -> str:
        return (f"{self.name}: {self._height:.1f}cm, "
                f"{self._age} days old")

    def show(self) -> None:
        print(f"{self}")

    def grow(self) -> None:
        self._height *= 1.03

    def age(self) -> None:
        self._age += 1

    def set_height(self, new_height: float) -> None:
        if (new_height < 0):
            print(f"{self.name}: Error, height can't be negative")
            print("Height update rejected")
        else:
            self._height = new_height
            print(f"Height updated: {self._height}cm")

    def get_height(self) -> None:
        print(f"{self.name}: Current height: {self._height:.1f}cm")

    def set_age(self, new_age: int) -> None:
        if (new_age < 0):
            print(f"{self.name}: Error, age can't be negative")
            print("Age update rejected")
        else:
            self._age = new_age
            print(f"Age updated: {self._age} days")

    def get_age(self) -> None:
        print(f"{self.name}: Current age: {self._age} days old")


class Flower(Plant):
    def __init__(self, name: str, height: float, age: int, color: str):
        super().__init__(name, height, age)
        self.color = color
        self.bloomed = "has not bloomed yet"
        print("=== Flower")

    def show(self) -> None:
        super().show()
        print(f"Color: {self.color}")
        print(f"{self.name} {self.bloomed}")

    def bloom(self) -> None:
        print(f"[asking the rose to bloom]")
        self.bloomed = "is blooming beautifully!"


class Tree(Plant):
    def __init__(self, name: str, height: float, age: int, trunk_diameter: int):
        super().__init__(name, height, age)
        self.trunk_diameter = trunk_diameter
        print("=== Tree")

    def show(self) -> None:
        super().show()
        print(f"Trunk diameter: {self.trunk_diameter:.1f}cm")

    def produce_shade(self) -> None:
        print("[asking the oak to produce shade]")
        print(f"Tree {self.name} now produces a shade of {self._height:.1f}cm "
              f"long and {self.trunk_diameter}cm wide")


class Vegetable(Plant):
    def __init__(self, name: str, height: float, age: int, harvest_season: str, nutritional_value: int):
        super().__init__(name, height, age)
        self.harvest_season = harvest_season
        self.nutritional_value = nutritional_value
        print("=== Vegetable")

    def show(self) -> None:
        super().show()
        print(f"Harvest season: {self.harvest_season}")
        print(f"Nutritional value: {self.nutritional_value}")


if __name__ == "__main__":
    print("=== Garden Plant Types ===")

    rose = Flower("Rose", 15, 10, "Red")
    rose.show()
    rose.bloom()
    rose.show()

    print()

    oak = Tree("Oak", 200, 365, 5)
    oak.show()
    oak.produce_shade()

    print()

    tomato = Vegetable("Tomato", 5, 10, "April", 0)
    tomato.show()
