class Plant:
    def __init__(self, name: str, height: float, age: int):
        self.p_name = name
        self.p_height = height
        self.p_age = age
        print(f"Created: {self}")

    def __repr__(self) -> str:
        return (f"{self.p_name}: {self.p_height:.1f}cm, {self.p_age} days old")

    def show(self) -> None:
        print(self)

    def grow(self) -> None:
        self.p_height *= 1.03

    def age(self) -> None:
        self.p_age += 1


if __name__ == "__main__":
    print("=== Plant Factory Output ===")

    rose = Plant("Rose", 25, 30)
    oak = Plant("Oak", 200, 365)
    cactus = Plant("Cactus", 5, 90)
    sunflower = Plant("Sunflower", 80, 45)
    fern = Plant("Fern", 15, 120)
