class Plant:
    def __init__(self, name: str, height: float, ltime: int) -> None:
        self._name = name
        if (height < 0):
            print(f"{self._name}: Error, height can't be negative")
            self._height = 0.0
        else:
            self._height = height
        if (ltime < 0):
            print(f"{self._name}: Error, age can't be negative")
            self._ltime = 0
        else:
            self._ltime = ltime

    def show(self) -> None:
        print(f"{self._name}: {round(self._height, 1)}cm, "
              f"{self._ltime} days old")

    def create(self) -> None:
        print("Plant created: ", end="")
        self.show()

    def grow(self) -> None:
        if (self._ltime > 20):
            self._height *= 1.02
        else:
            self._height *= 1.04

    def age(self) -> None:
        self._ltime += 1

    def get_height(self) -> float:
        return self._height

    def get_age(self) -> int:
        return self._ltime

    def set_height(self, new_height: float) -> None:
        if (new_height < 0.0):
            print(f"{self._name}: Error, height can't be negative")
            print("Height update rejected")
        else:
            self._height = new_height
            print(f"Height updated: {round(self._height)}cm")

    def set_age(self, new_age: int) -> None:
        if (new_age < 0):
            print(f"{self._name}: Error, age can't be negative")
            print("Age update rejected")
        else:
            self._ltime = new_age
            print(f"Age updated: {self._ltime} days")

    def curr_state(self) -> None:
        print("Current state: ", end="")
        self.show()


class Flower(Plant):
    def __init__(self, name: str, height: float, ltime: int, color: str):
        print("=== Flower")
        super().__init__(name, height, ltime)
        self._color = color

    def bloom(self) -> None:
        print(f"{self.name} is blooming beautifully!")

    def show(self) -> None:
        Plant.show(self)
        print(f" Color: {self._color}")


class Tree(Plant):
    def __init__(self, name: str, height: float, ltime: int,
                 trunk_diameter: float):
        print("=== Tree")
        super().__init__(name, height, ltime)
        self._trunk_diameter = trunk_diameter

    def produce_shade(self, shade_size) -> None:
        print("asking the oak to produce shade")

    def show(self) -> None:
        Plant.show(self)
        print(f" Trunk diameter: {self._trunk_diameter}")


class Vegetable(Plant):
    def __init__(self, name: str, height: float, ltime: int,
                 harvest: str, nutri_val: int):
        print("=== Vegetable")
        super().__init__(name, height, ltime)
        self._harvest = harvest
        self._nutri_val = nutri_val

    def show(self) -> None:
        Plant.show(self)
        print(f" Harvest season: {self._harvest}")
        print(f" Nutritional value: {self._nutri_val}")


flower = Flower("Rose", 15.0, 10, "Red")
flower.show()
tree = Tree("Oak", 200.0, 365, 5.0)
tree.show()
vegetable = Vegetable("Tomato", 5.0, 10, "April", 0)
vegetable.show()
