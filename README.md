# Hash Tables

An academic exploration of a hash table data structure in C.

## Overview

### Hashing

**[Hashing](https://csrc.nist.gov/glossary/term/hashing)** is the process of using a mathematical algorithm against data to produce a numeric value that is representative of that data.

### Hash Function

A **[Hash Function](https://en.wikipedia.org/wiki/Hash-function)** is any function that takes an input of any size and converts it into a fixed-length string of characters or numbers. This is the simplest option and works best when $m$ is a prime that isn't close to a power of $1$:

$$
h(k) = k \bmod m
$$

### Hash Table

A **[Hash Table](https://en.wikipedia.org/wiki/Hash_table)** is a data structure that stores elements in key-value pairs.

Say we have the following key value pairs that we want to store: ${(15, 25), (23, 63), (12, 22), (48, 78), (30, 0)}$.

| Key | Index (based on hash function) | Value |
|-----|--------------------------------|-------|
| 15  | `15 % 10 = 5`                  |   25  |
| 23  | `23 % 10 = 3`                  |   63  |
| 12  | `12 % 10 = 2`                  |   22  |
| 48  | `48 % 10 = 8`                  |   78  |
| 30  | `30 % 10 = 0`                  |    0  |

When the hash function is applied to the key, we end up with the index where the value should live inside the hash table.

| position | 0 | 1 |  2 |  3 | 4 |  5 | 6 | 7 |  8 | 9 |
|----------|---|---|----|----|---|----|---|---|----|---|
| value    | 0 | - | 22 | 63 | - | 25 | - | - | 78 | - |
