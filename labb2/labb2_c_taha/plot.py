import math

import matplotlib.pyplot as plt


methods_data = {}
current_method = ""
current_order = ""

# 1. Read and group all the data
with open("data.txt", "r") as file:
    for line in file:
        line = line.strip()
        if not line:
            continue

        if line.startswith("Method:"):
            current_method = line.split(":", 1)[1].strip()
            # Create a new category for the method if it doesn't exist
            if current_method not in methods_data:
                methods_data[current_method] = {}

        elif line.startswith("order:"):
            current_order = line.split(":", 1)[1].strip()
            # Create lists for the x and y coordinates
            methods_data[current_method][current_order] = {"x": [], "y": []}

        else:
            # Parse the numbers
            values = line.split("|")
            if len(values) >= 2 and current_method and current_order:
                methods_data[current_method][current_order]["x"].append(float(values[0]))
                methods_data[current_method][current_order]["y"].append(float(values[1]))


def print_summary():
    print("\nLoaded data:")
    print(f"{'Algorithm':<28} {'Data set':<14} {'Points':>6} {'Input range':>18} {'Max ms':>10}")
    print("-" * 82)

    for method, orders in methods_data.items():
        for order, data in orders.items():
            if data["x"]:
                input_range = f"{int(min(data['x']))}-{int(max(data['x']))}"
                max_time = max(data["y"])
            else:
                input_range = "-"
                max_time = 0

            print(f"{method:<28} {order:<14} {len(data['x']):>6} {input_range:>18} {max_time:>10.2f}")


def plot_algorithms_by_method():
    methods = list(methods_data.keys())
    columns = 2
    rows = math.ceil(len(methods) / columns)

    fig, axes = plt.subplots(rows, columns, figsize=(14, max(5, rows * 4)), squeeze=False)
    axes = axes.flatten()

    for ax, method in zip(axes, methods):
        orders = methods_data[method]

        for order, data in orders.items():
            if data["x"]:
                ax.plot(data["x"], data["y"], marker="o", linewidth=2, label=order)

        ax.set_title(method)
        ax.set_xlabel("Input size (N)")
        ax.set_ylabel("Average execution time (ms)")
        ax.grid(True, linestyle="--", alpha=0.6)
        ax.legend(title="Data set")

    for ax in axes[len(methods):]:
        ax.remove()

    fig.suptitle("Performance per algorithm", fontsize=16)
    fig.tight_layout()


def plot_algorithms_by_dataset():
    data_sets = []
    for orders in methods_data.values():
        for order in orders:
            if order not in data_sets:
                data_sets.append(order)

    columns = 2
    rows = math.ceil(len(data_sets) / columns)

    fig, axes = plt.subplots(rows, columns, figsize=(14, max(5, rows * 4)), squeeze=False)
    axes = axes.flatten()

    for ax, order in zip(axes, data_sets):
        for method, orders in methods_data.items():
            if order not in orders:
                continue

            data = orders[order]
            if data["x"]:
                ax.plot(data["x"], data["y"], marker="o", linewidth=2, label=method)

        ax.set_title(order)
        ax.set_xlabel("Input size (N)")
        ax.set_ylabel("Average execution time (ms)")
        ax.grid(True, linestyle="--", alpha=0.6)
        ax.legend(title="Algorithm")

    for ax in axes[len(data_sets):]:
        ax.remove()

    fig.suptitle("Performance per data set", fontsize=16)
    fig.tight_layout()


# 2. Draw the graphs
if not methods_data:
    raise ValueError("No data was found in data.txt")

if len(methods_data) == 1:
    print("Only one algorithm was found in data.txt. Add/run the other algorithms to compare them too.")

print_summary()
plot_algorithms_by_method()
plot_algorithms_by_dataset()

# Show all figures at the same time
plt.show()
