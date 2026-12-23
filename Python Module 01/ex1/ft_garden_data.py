class Plant:
    def __init__(self, name, height, age):
        self.p_name = name
        self.p_height = height
        self.p_age = age

    def __repr__(self) -> str:
        return (f"{self.p_name}: {self.p_height}cm, {self.p_age} days old")

    def show(self) -> None:
        print(self)


if __name__ == "__main__":
    print("=== Garden Plant Registry ===")

    rose = Plant("Rose", 25, 30)
    sunflower = Plant("Sunflower", 80, 45)
    cactus = Plant("Cactus", 15, 120)
    rose.show()
    sunflower.show()
    cactus.show()
