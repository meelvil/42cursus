def recursive_helper(start, days) -> None:
    if start > days:
        print("Harvest time!")
        return
    print(f"Day {start}")
    recursive_helper(start + 1, days)

def ft_count_harvest_recursive() -> None:
    days = int(input("Days until harvest: "))
    recursive_helper(1, days)