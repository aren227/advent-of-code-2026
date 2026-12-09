import numpy as np


def solve():
    with open("input.txt") as f:
        lines = f.readlines()
        lines = [l.strip().split(" ") for l in lines]

    names = []

    def assign_name(n):
        if n in names:
            return names.index(n)
        names.append(n)
        return len(names) - 1

    A, b = [], []

    def append_xb(d, p):
        A.append({k * 2: v for k, v in d.items()})
        b.append(p[0])
        A.append({k * 2 + 1: v for k, v in d.items()})
        b.append(p[1])

    for l in lines:
        if len(l) == 4:
            i = assign_name(l[0])
            p = [int(it) for it in l[3].split(",")]
            append_xb({i: 1}, p)
        elif len(l) == 5:
            i = assign_name(l[0])
            p = [int(it) for it in l[2].split(",")]
            j = assign_name(l[4])
            append_xb({i: 1, j: -1}, p)
        else:
            i = assign_name(l[0])
            j = assign_name(l[3])
            k = assign_name(l[5])
            append_xb({j: -1, i: 2, k: -1}, [0, 0])

    A_np = []
    for it in A:
        arr = [0] * (len(names) * 2)
        for k, v in it.items():
            arr[k] = v
        A_np.append(arr)

    A_np = np.array(A_np)
    b_np = np.array(b)

    # SOLVE
    x = np.linalg.lstsq(A_np, b_np, rcond=None)[0]
    print(x)

    ans_idx = names.index("X")
    print(f"{round(x[ans_idx * 2])},{round(x[ans_idx * 2 + 1])}")


if __name__ == "__main__":
    solve()
