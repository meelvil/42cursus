def input_temperature(temp_str) -> int:
    print(f"Input data is '{temp_str}'")

    temperature = int(temp_str)

    print(f"Temperature is now {temperature}°C")
    return temperature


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


if __name__ == "__main__":
    print("=== Garden Temperature ===")

    print()

    test_temperature()

    print()

    print("All tests completed - program didn't crash!")
