"""Check the output of the four C++ programs built by make."""

import os
import subprocess
from pathlib import Path


def output(program):
    path = Path.cwd() / (program + (".exe" if os.name == "nt" else ""))
    return subprocess.check_output([path], text=True, timeout=10).strip().splitlines()


def numbers(line):
    return [int(value) for value in line.split("{", 1)[1].rstrip("}").split(",")]


for program in ("bubblesort", "mergesort"):
    before, after = output(program)
    assert numbers(after) == sorted(numbers(before)), program

assert output("findlargest")[0].endswith("is 99")
assert [line.split()[-1] for line in output("compare_arg")] == ["22", "45", "defgh", "klmno"]
print("All four example programs passed.")
