import random
import os

random.seed(42)

sizes = [100, 250, 500, 1000, 2000, 4000, 8000]

os.makedirs("tests", exist_ok=True)

for size in sizes:
    numbers = [
        round(random.uniform(-1000, 1000), 2)
        for i in range(size)
    ]

    filename = f"tests/data_{size}.txt"

    with open(filename, "w", encoding="ascii") as file:
        file.write(" ".join(map(str, numbers)))

    print(f"Создан файл: {filename}")
