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


if __name__ == "__main__":
    plant = Plant("Rose", 15.0, 10)

    print("=== Garden Security System ===")
    plant.create()
    print("\n")
    plant.set_height(25.0)
    plant.set_age(30)
    print("\n")
    plant.set_height(-10)
    plant.set_age(-5)
    print("\n")
    plant.curr_state()
