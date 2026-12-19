import csv
import matplotlib.pyplot as plt

sizes = []
insertion = []
merge = []

with open("benchmark.csv", "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        sizes.append(int(row["size"]))
        insertion.append(float(row["insertion_seconds"]))
        merge.append(float(row["merge_seconds"]))

if len(sizes) < 6:
    print("Недостаточно данных для построения графика.")
    exit()

plt.figure(figsize=(10, 6))

plt.plot(sizes, insertion, marker="o",
         label="Прямые вставки")

plt.plot(sizes, merge, marker="o",
         label="Сортировка слиянием")

plt.xscale("log")

if all(x > 0 for x in insertion + merge):
    plt.yscale("log")

plt.xlabel("Количество элементов")
plt.ylabel("Время сортировки (секунды)")

plt.title("Сравнение алгоритмов сортировки")

plt.grid(True)
plt.legend()

plt.savefig("benchmark.png", dpi=200)
plt.show()
