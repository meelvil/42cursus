def garden_operations(operation_number: int) -> None:
    if operation_number == 0:
        value_error = "abc"
        print(f"{int(value_error)}")

    elif operation_number == 1:
        print(f"{1 / 0}")

    elif operation_number == 2:
        open("./idontexist.txt")

    elif operation_number == 3:
        print("Hello" + 14)

    else:
        print("Operation completed successfully")
        return


def test_error_types() -> None:
    i = 0
    for i in (0, 1, 2, 3, 4):
        try:
            print(f"Testing operation {i}...")
            garden_operations(i)
        except ValueError as err:
            print(f"Caught ValueError: {err}")
        except ZeroDivisionError as err:
            print(f"Caught ZeroDivisionError: {err}")
        except FileNotFoundError as err:
            print(f"Caught FileNotFoundError: {err}")
        except TypeError as err:
            print(f"Caught TypeError: {err}")


if __name__ == "__main__":
    print("=== Garden Error Types Demo ===")

    test_error_types()

    print()

    print("All error types tested successfully!")
