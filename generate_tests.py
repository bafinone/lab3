from pathlib import Path
import random

SIZES = [100, 250, 500, 1000, 2000, 4000, 8000]


def main():
    tests_dir = Path("tests")
    tests_dir.mkdir(exist_ok=True)
    generator = random.Random(20261211)

    for size in SIZES:
        values = [generator.randint(-100000, 100000) for _ in range(size)]
        path = tests_dir / f"data_{size}.txt"
        path.write_text(" ".join(map(str, values)) + "\n", encoding="utf-8")
        print(f"Создан {path}: {size} чисел")


if __name__ == "__main__":
    main()
