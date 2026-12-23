class Plant:
    def __init__(self, name: str, height: float, age: int):
        self.p_name = name
        self._p_height = height
        self._p_age = age
        print(f"Plant created: {self}")

    def __repr__(self) -> str:
        return (f"{self.p_name}: {self._p_height:.1f}cm, "
                f"{self._p_age} days old")

    def show(self) -> None:
        print(f"Current state: {self}")

    def grow(self) -> None:
        self._p_height *= 1.03

    def age(self) -> None:
        self._p_age += 1

    def set_height(self, new_height: float) -> None:
        if (new_height < 0):
            print(f"{self.p_name}: Error, height can't be negative")
            print("Height update rejected")
        else:
            self._p_height = new_height
            print(f"Height updated: {self._p_height}cm")

    def get_height(self) -> None:
        print(f"{self.p_name}: Current height: {self._p_height:.1f}cm")

    def set_age(self, new_age: int) -> None:
        if (new_age < 0):
            print(f"{self.p_name}: Error, age can't be negative")
            print("Age update rejected")
        else:
            self._p_age = new_age
            print(f"Age updated: {self._p_age} days")

    def get_age(self) -> None:
        print(f"{self.p_name}: Current age: {self._p_age} days old")


if __name__ == "__main__":
    print("=== Garden Security System ===")

    rose = Plant("Rose", 15, 10)

    print()

    rose.set_height(25)
    rose.set_age(30)

    print()

    rose.set_height(-10)
    rose.set_age(-20)

    print()

    rose.show()
    rose.get_height()
    rose.get_age()
