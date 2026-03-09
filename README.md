# C Python Structures

Simple C implementations of Python-like data structures. Each file is independent and includes its own test examples.

##  Files

| File | Description | Like Python's |
|------|-------------|---------------|
| `str.c` | String with basic operations | `str` |
| `list.c` | Dynamic array list | `list` |
| `dict.c` | Ordered dictionary (maintains order) | `dict` (OrderedDict) |
| `map.c` | Hash table based dictionary | `dict` |
| `hashmap.c` | HashMap with resizing | `dict` |

##  Compile and Run

```bash
# Compile each file separately
gcc str.c -o str && ./str
gcc list.c -o list && ./list
gcc dict.c -o dict && ./dict
gcc map.c -o map && ./map
gcc hashmap.c -o hashmap && ./hashmap

# Or compile all at once
gcc -o str str.c && ./str
gcc -o list list.c && ./list
gcc -o dict dict.c && ./dict
gcc -o map map.c && ./map
gcc -o hashmap hashmap.c && ./hashmap
