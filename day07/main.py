import re
from collections import Counter
from dataclasses import dataclass
from typing import Self

import numpy as np
from scipy.linalg import null_space

type Id = str
type Inst = Absolute | Between | Relative


@dataclass(frozen=True)
class Vec2:
    value: tuple[int, int]

    def parse(s: str) -> Self:
        return Vec2(tuple(int(c) for c in s.split(",")))

    def x(self) -> int:
        return self.value[0]

    def y(self) -> int:
        return self.value[1]

    def __add__(self, other: Self) -> Self:
        return Vec2(tuple(a + b for a, b in zip(self.value, other.value)))

    def __sub__(self, other: Self) -> Self:
        return Vec2(tuple(a - b for a, b in zip(self.value, other.value)))

    def __mul__(self, k: int) -> Self:
        return Vec2(tuple(a * k for a in self.value))

    def __div__(self, k: int) -> Self:
        return Vec2(tuple(a / k for a in self.value))

    __rmul__ = __mul__
    __rdiv__ = __div__

    def __truediv__(self, k: int) -> Self:
        assert all(a % k == 0 for a in self.value), f"{self} not divisible by {k}"
        return Vec2(tuple(a // k for a in self.value))


@dataclass
class Absolute:
    result: Id
    value: Vec2


@dataclass
class Between:
    result: Id
    references: tuple[Id, Id]


@dataclass
class Relative:
    result: Id
    reference: Id
    offset: Vec2


def parse(
    file,
) -> tuple[Counter, list[Inst]]:
    insts = []

    with open(file) as f:
        for line in f:
            tokens = line.rstrip("\n").split(" ")

            if tokens[2] == "between":
                insts.append(Between(tokens[0], (tokens[3], tokens[5])))
            elif tokens[2] == "at":
                insts.append(Absolute(tokens[0], Vec2.parse(tokens[3])))
            else:
                insts.append(Relative(tokens[0], tokens[4], Vec2.parse(tokens[2])))

    return insts


def inst_to_equation(
    loc_count: int, inst: Inst, lookup: dict[Id, Id]
) -> tuple[list[int], int]:
    row = [0.0] * loc_count
    b = [0.0] * 2
    if isinstance(inst, Absolute):
        row[lookup[inst.result]] = 1.0
        b = [float(inst.value.x()), float(inst.value.y())]
    elif isinstance(inst, Relative):
        row[lookup[inst.result]] = 1.0
        row[lookup[inst.reference]] = -1.0
        b = [float(inst.offset.x()), float(inst.offset.y())]
    elif isinstance(inst, Between):
        row[lookup[inst.result]] = -2.0
        row[lookup[inst.references[0]]] = 1.0
        row[lookup[inst.references[1]]] = 1.0

    return row, b


if __name__ == "__main__":
    insts = parse("day07/input.txt")

    lut = {}
    for i in insts:
        locations = []
        if isinstance(i, Absolute):
            locations.append(i.result)
        elif isinstance(i, Between):
            locations.extend(i.references)
            locations.append(i.result)
        elif isinstance(i, Relative):
            locations.append(i.reference)
            locations.append(i.result)
        for l in locations:
            if l not in lut:
                lut[l] = len(lut)

    A = []
    b = []
    for i in insts:
        row, b_ = inst_to_equation(len(lut), i, lut)
        A.append(row)
        b.append(b_)

    x, *_ = np.linalg.lstsq(A, b, rcond=None)
    N = null_space(A)

    if np.allclose(N[[lut["SHOVEL"], lut["X"]]], 0):
        print(x[lut["SHOVEL"]])
        print(x[lut["X"]])
    else:
        print("Unsolvable for SHOVEL and/or X")
