# MEGASPAN | Engineering simulation prototype

A first-person bridge-construction game in active development. The prototype explores material delivery, crane assembly and operation, physical connections, bridge placement and a vehicle crossing trial.

![Bridge crossing](graphics/crossing.png)

## C++20 engineering sample

This public repository contains the actual graph-connectivity module extracted from the native structural core, with its existing regression tests. Given a graph of structural members and anchors, it identifies connected groups that remain anchored and groups that become detached after selected edges are removed.

- STL containers, adjacency lists and iterative breadth-first traversal
- Input validation: duplicate IDs, invalid endpoints, invalid cuts and size limits
- Deterministic component ordering
- Regression cases for alternative load paths, isolated nodes and a 10,000-node graph

### Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

## Gameplay development captures

| Crane assembly | Material handling |
| --- | --- |
| ![Assembly](graphics/assembly.png) | ![Unloading](graphics/unloading.png) |

**Stack:** C++20, STL, CMake, CTest, Godot, GDScript and Blender.  
**Status:** development prototype; the full game, assets and structural solver remain private. The graph module models connectivity, not certified structural safety. Screenshots are development captures, not a shipping product. AI-assisted independent development; published as a portfolio sample, not professional engineering certification.
