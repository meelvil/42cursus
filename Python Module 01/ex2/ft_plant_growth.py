class Plant:
    def __init__(self, name: str, height: float, ltime: int) -> None:
        self.name = name
        self.height = height
        self.ltime = ltime

    def show(self) -> None:
        print(f"{self.name}: {round(self.height, 1)}cm, {self.ltime} days old")

    def grow(self) -> None:
        if (self.ltime > 20):
            self.height *= 1.02
        else:
            self.height *= 1.04

    def age(self) -> None:
        self.ltime += 1


if __name__ == "__main__":
    rose = Plant("Rose", 25.0, 30)
    baseheight = rose.height

    print("=== Garden Plant Growth ===")
    rose.show()

    for days in range(1, 8):
        print(f"=== Day {days} ===")
        rose.age()
        rose.grow()
        rose.show()

    finalheight = rose.height
    print(f"Growth this week: {round(finalheight - baseheight, 1)}cm")
