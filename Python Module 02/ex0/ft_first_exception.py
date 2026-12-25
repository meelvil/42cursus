def input_temperature(temp_str) -> int:
    print(f"Input data is '{temp_str}'")
    try:
        temperature = int(temp_str)
        print(f"Temperature is now {temperature}°C")
        return temperature
    except ValueError as e:
        print(f"Caught input_temperature error: {e}")
        return 0


def test_temperature() -> None:
    input_temperature("25")
    print()
    input_temperature("abc")


if __name__ == "__main__":
    print("=== Garden Temperature ===")

    print()

    test_temperature()

    print()

    print("All tests completed - program didn't crash!")
