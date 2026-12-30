class GardenError(Exception):
    def __init__(self, message: str = "Unknown garden error"):
        super().__init__(message)


class PlantError(GardenError):
    def __init__(self, message: str = "Unknown plant error"):
        super().__init__(message)


class WaterError(GardenError):
    def __init__(self, message: str = "Unknown water error"):
        super().__init__(message)


def plant() -> None:
    raise PlantError("The tomato plant is wilting!")


def water() -> None:
    raise WaterError("Not enough water in the tank!")


def test_garden() -> None:
    try:
        plant()
    except GardenError as err:
        print(f"Caught GardenError: {err}")
    try:
        water()
    except GardenError as err:
        print(f"Caught GardenError: {err}")


def test_plant() -> None:
    try:
        plant()
    except PlantError as err:
        print(f"Caught PlantError: {err}")


def test_water() -> None:
    try:
        water()
    except WaterError as err:
        print(f"Caught WaterError: {err}")


if __name__ == "__main__":
    print("=== Custom Garden Errors Demo ===")

    print()

    print("Testing PlantError...")
    test_plant()

    print()

    print("Testing WaterError...")
    test_water()

    print()

    print("Testing catching all garden errors...")
    test_garden()

    print()

    print("All custom error types work correctly!")
