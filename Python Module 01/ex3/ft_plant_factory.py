class Plant:
    def __init__(self, name: str, height: float, ltime: int) -> None:
        self.name = name
        self.height = height
        self.ltime = ltime

    def show(self) -> None:
        print(f"{self.name}: {round(self.height, 1)}cm, {self.ltime} days old")

    def create(self) -> None:
        print("Created: ", end="")
        self.show()

    def grow(self) -> None:
        if (self.ltime > 20):
            self.height *= 1.02
        else:
            self.height *= 1.04

    def age(self) -> None:
        self.ltime += 1


if __name__ == "__main__":
    rose = Plant("Rose", 25.0, 30)
    oak = Plant("Oak", 200.0, 365)
    cactus = Plant("Cactus", 5.0, 90)
    sunflower = Plant("Sunflower", 80.0, 45)
    fern = Plant("Fern", 15.0, 120)

    print("=== Plant Factory Output ===")
    rose.create()
    oak.create()
    cactus.create()
    sunflower.create()
    fern.create()
