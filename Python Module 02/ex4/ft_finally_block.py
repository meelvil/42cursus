class PlantError(Exception):
    def __init__(self, message: str = "Unknown plant error") -> None:
        super().__init__(message)


def water_plant(plant_name: str) -> None:
    if plant_name == plant_name.capitalize():
        print(f"Watering {plant_name}: [OK]")
    else:
        raise PlantError(f"Invalid plant name to water: '{plant_name}'")


def test_watering_system(plant1: str, plant2: str, plant3: str) -> None:
    print("Opening watering system")

    try:
        water_plant(plant1)
        water_plant(plant2)
        water_plant(plant3)
    except PlantError as err:
        print(f"Caught PlantError: {err}")
        print(".. ending tests and returning to main")
    finally:
        print("Closing watering system")


if __name__ == "__main__":
    print("=== Garden Watering System ===")

    print()

    print("Testing valid plants...")
    test_watering_system("Tomato", "Lettuce", "Carrots")

    print()

    print("Testing invalid plants...")
    test_watering_system("Tomato", "lettuce", "Carrots")

    print()

    print("Cleanup always happens, even with errors!")
