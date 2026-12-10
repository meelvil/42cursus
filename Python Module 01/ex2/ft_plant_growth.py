class Plant:
    def __init__(self, name: str, height: float, day: int) -> None:
        self.name = name
        self.height = height
        self.day = day

    def show(self) -> None:
        print(f"{self.name}: {round(self.height, 1)}, {self.day} days old")

    def grow(self) -> None:
        self.height *= 1.03

    def age(self) -> None:
        self.day += 1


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
