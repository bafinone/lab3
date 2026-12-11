import csv
from pathlib import Path

import matplotlib.pyplot as plt


CSV_PATH = Path("benchmark.csv")
IMAGE_PATH = Path("benchmark.png")


def main():
    if not CSV_PATH.exists():
        raise SystemExit("Сначала запустите make bench, чтобы создать benchmark.csv")

    sizes = []
    insertion_times = []
    merge_times = []

    with CSV_PATH.open(newline="", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        for row in reader:
            sizes.append(int(row["size"]))
            insertion_times.append(float(row["insertion_seconds"]))
            merge_times.append(float(row["merge_seconds"]))

    if len(sizes) < 6:
        raise SystemExit("Для графика нужно не менее шести точек")

    plt.figure(figsize=(9, 5.5))
    plt.plot(sizes, insertion_times, marker="o", label="Сортировка прямыми вставками")
    plt.plot(sizes, merge_times, marker="s", label="Сортировка слиянием")
    plt.xlabel("Количество элементов")
    plt.ylabel("Среднее время сортировки, с")
    plt.title("Сравнение сортировок прямыми вставками и слиянием")
    plt.xscale("log")
    plt.yscale("log")
    plt.grid(True, which="both", linestyle="--", alpha=0.5)
    plt.legend()
    plt.tight_layout()
    plt.savefig(IMAGE_PATH, dpi=160)
    print(f"График сохранён в {IMAGE_PATH}")


if __name__ == "__main__":
    main()
