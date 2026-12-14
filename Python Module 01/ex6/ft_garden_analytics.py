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
        self.check_age(self)

    @classmethod
    def unknown_plant(cls, self) -> None:
        if (self._name == "Unknown plant"):
            self._height = 0.0
            self._ltime = 0
            print("=== Anonymous")

    @staticmethod
    def check_age(self) -> None:
        print("=== Check year-old")
        result = "False"
        if (self._ltime > 365):
            result = "True"
        print(f"Is {self._ltime} days more than a year? -> {result}")

    def show(self) -> None:
        print(f"{self._name}: {round(self._height, 1)}cm, "
              f"{self._ltime} days old")

    def create(self) -> None:
        print("Plant created: ", end="")
        self.show()

    def grow(self) -> None:
        if (self._ltime > 20):
            self._height *= 1.04
        else:
            self._height *= 1.1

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
    def __init__(self, name: str, height: float, ltime: int, color: str,
                 bloomed: int):
        super().__init__(name, height, ltime)
        self._color = color
        self._bloomed = 0
        print("=== Flower")

    def bloom(self) -> None:
        self._bloomed = 1

    def show(self) -> None:
        Plant.show(self)
        print(f" Color: {self._color}")
        if (self._bloomed == 1):
            print(f" {self._name} is blooming beautifully!")
        else:
            print(f" {self._name} has not bloomed yet")


class Tree(Plant):
    def __init__(self, name: str, height: float, ltime: int,
                 trunk_diameter: float):
        super().__init__(name, height, ltime)
        self._trunk_diameter = trunk_diameter
        print("=== Tree")

    def produce_shade(self) -> None:
        print(f"Tree {self._name} now produces a shade of "
              f"{self._height}cm long and {self._trunk_diameter}cm wide.")

    def show(self) -> None:
        Plant.show(self)
        print(f" Trunk diameter: {self._trunk_diameter}")


class Vegetable(Plant):
    def __init__(self, name: str, height: float, ltime: int,
                 harvest: str, nutri_val: int):
        super().__init__(name, height, ltime)
        self._harvest = harvest
        self._nutri_val = nutri_val
        print("=== Vegetable")

    def show(self) -> None:
        Plant.show(self)
        print(f" Harvest season: {self._harvest}")
        print(f" Nutritional value: {self._nutri_val}")

    def evolve(self, days: int) -> None:
        for i in range(days):
            self._ltime += 1
            self._nutri_val += 1
            self.grow()


print("=== Garden Analytics ===")
flower = Flower("Unknown plant", 15.0, 366, "Red", 0)
flower.show()
