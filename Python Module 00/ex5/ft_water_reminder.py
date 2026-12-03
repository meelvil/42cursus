def ft_water_reminder() -> None:
    lastwatering = int(input("Days since last watering: "))
    
    if lastwatering > 2:
        print("Water the plants!")
    else:
        print("Plants are fine")