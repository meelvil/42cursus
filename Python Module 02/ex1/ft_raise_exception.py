def input_temperature(temp_str: str) -> int:
    print(f"Input data is '{temp_str}'")

    temperature = int(temp_str)

    if (temperature < 0):
        scale = "cold"
        minmax = "min 0°C"

    elif (temperature > 40):
        scale = "hot"
        minmax = "max 40°C"

    else:
        print(f"Temperature is now {temperature}°C")
        return temperature

    raise ValueError(f"{temperature}°C is too {scale} for plants ({minmax})")


def test_temperature() -> None:
    try:
        input_temperature("25")
    except ValueError as err:
        print(f"Caught input_temperature error: {err}")

    print()

    try:
        input_temperature("abc")
    except ValueError as err:
        print(f"Caught input_temperature error: {err}")

    print()

    try:
        input_temperature("100")
    except ValueError as err:
        print(f"Caught input_temperature error: {err}")

    print()

    try:
        input_temperature("-50")
    except ValueError as err:
        print(f"Caught input_temperature error: {err}")


if __name__ == "__main__":
    print("=== Garden Temperature Checker ===")

    print()

    test_temperature()

    print()

    print("All tests completed - program didn't crash!")
