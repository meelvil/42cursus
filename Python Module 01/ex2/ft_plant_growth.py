class Plant:
    def __init__(self, name: str, height: float, age: int):
        self.p_name = name
        self.p_height = height
        self.p_age = age

    def __repr__(self) -> str:
        return (f"{self.p_name}: {self.p_height:.1f}cm, "
                f"{self.p_age} days old")

    def show(self) -> None:
        print(self)

    def grow(self) -> None:
        self.p_height *= 1.03

    def age(self) -> None:
        self.p_age += 1


if __name__ == "__main__":
    print("=== Garden Plant Growth ===")

    rose = Plant("Rose", 25, 30)
    start_height = rose.p_height

    rose.show()

    for i in range(1, 8):
        print(f"=== Day {i} ===")
        rose.grow()
        rose.age()
        rose.show()

    print(f"Growth this week: {round(rose.p_height - start_height, 1)}cm")
