import pandas as pd
import matplotlib.pyplot as plt


# LOAD CSV

df = pd.read_csv("results.csv")
print(df)


# PHASE 1

phase1 = df[df["Phase"] == "Phase1"]

pivot1 = phase1.pivot(
    index="Dataset",
    columns="Algorithm",
    values="TimeMs"
)

pivot1.plot(kind="bar")

plt.title("Phase 1: Insertion Sort vs Selection Sort")
plt.xlabel("Dataset Type")
plt.ylabel("Average Time (ms)")
plt.xticks(rotation=0)
plt.tight_layout()

plt.savefig("phase1.png", dpi=300)

plt.show()


# PHASE 2

phase2 = df[df["Phase"] == "Phase2"]

pivot2 = phase2.pivot(
    index="Dataset",
    columns="Algorithm",
    values="TimeMs"
)

pivot2.plot(kind="bar")

plt.title("Phase 2: Top 500 Extraction")
plt.xlabel("Method")
plt.ylabel("Time (ms)")
plt.xticks(rotation=0)
plt.tight_layout()

plt.savefig("phase2.png", dpi=300)

plt.show()


# PHASE 3

phase3 = df[df["Phase"] == "Phase3"]

pivot3 = phase3.pivot(
    index="Algorithm",
    columns="N",
    values="TimeMs"
)

pivot3.plot(kind="bar")

plt.title("Phase 3: Heap Sort vs Radix Sort")
plt.xlabel("Algorithm")
plt.ylabel("Time (ms)")
plt.tight_layout()

plt.savefig("phase3.png", dpi=300)

plt.show()


# CROSSOVER GRAPH

crossover = df[df["Phase"] == "Crossover"]

plt.figure()

for algorithm in ["Heap Sort", "Radix Sort"]:
    data = crossover[
        crossover["Algorithm"] == algorithm
    ]

    plt.plot(
        data["N"],
        data["TimeMs"],
        marker="o",
        label=algorithm
    )

plt.title("Heap Sort vs Radix Sort - Crossover")
plt.xlabel("Dataset Size (N)")
plt.ylabel("Time (ms)")
plt.legend()
plt.grid(True)
plt.tight_layout()

plt.savefig("crossover.png", dpi=300)

plt.show()


print("\nGraphs created:")
print("phase1.png")
print("phase2.png")
print("phase3.png")
print("crossover.png")