def ft_seed_inventory(seed_type: str, quantity: int, unit: str) -> None:
    seedcap = seed_type.capitalize()
    if unit == "packets":
        print(f"{seedcap} seeds: {quantity} {unit} available")
    elif unit == "grams":
        print(f"{seedcap} seeds: {quantity} {unit} total")
    elif unit == "area":
        print(f"{seedcap} seeds: covers {quantity} square meters")
    else:
        print("Unknown unit type")