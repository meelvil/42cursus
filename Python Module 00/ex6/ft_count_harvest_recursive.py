def ft_count_harvest_recursive() -> None:
    days = int(input("Days until harvest: "))

    def days_count(i : int) -> None:
        if (i > days):
            print("Harvest time!")
            return
        print(f"Day {i}")
        days_count(i + 1)

    days_count(1)
