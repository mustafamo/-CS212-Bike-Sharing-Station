# CS212 Bike Sharing Station

A C++ console application for managing a bike sharing station, with separate admin and customer menus.

## Data structures and algorithms

- Linked list: bike inventory
- Binary search tree: bikes indexed by ID
- Queue: rental requests
- Stack: recent returns
- Merge sort: sorting bikes by price

## Project layout

```
include/   header files
src/       source files
Source_Code.sln       Visual Studio solution
```

## Build and run (Windows)

**Visual Studio:** open `Source_Code.sln` and press F5.

**g++ (MSYS2):**

```
g++ -std=c++14 -Iinclude src/*.cpp -o bike_station.exe
./bike_station.exe
```
