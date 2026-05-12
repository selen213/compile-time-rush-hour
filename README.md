# Compile-Time Rush Hour 🚗

An advanced C++ template metaprogramming project implementing the Rush Hour puzzle game entirely at compile time using recursive templates, type-level programming, and compile-time board transformations.

Developed as part of an advanced Object-Oriented Programming / C++ metaprogramming project.

---

## Overview

This project implements a compile-time Rush Hour game engine in C++ using template metaprogramming techniques.

The system models:

- Vehicles
- Game boards
- Vehicle movement
- Collision checking
- Win-condition validation
- Board transformations
- Puzzle solution verification

All computations are performed during compilation using recursive template logic and type-level computation.

---

## Features

### Compile-Time Game Logic

- Compile-time board representation
- Compile-time vehicle movement
- Compile-time collision detection
- Compile-time board validation
- Compile-time win checking
- Compile-time solution verification

### Template Metaprogramming

- Recursive templates
- Type-level programming
- Static assertions
- Compile-time recursion
- Template specialization
- Type transformations

### Advanced Board Operations

- Matrix transposition
- Row/column manipulation
- Vehicle boundary detection
- Multi-step movement handling
- Direction-based movement validation

---

## Technologies

- C++
- Template Metaprogramming
- Compile-Time Computation
- Generic Programming

---

## Core Components

### `RushHour.h`

Implements:

- Game logic
- Win-condition checking
- Solution validation
- Car searching algorithms

### `MoveVehicle.h`

Handles:

- Vehicle movement
- Collision validation
- Multi-step movement
- Directional movement rules

### `TransposeList.h`

Implements compile-time matrix transposition for handling vertical movement logic.

### `List.h`

Custom compile-time linked-list/type-list implementation supporting:

- Index access
- Element replacement
- Recursive traversal

### `Subject.h` / `Observer.h`

Implements the Observer design pattern using generic templates.

---

## Key Concepts Demonstrated

- Template Metaprogramming
- Recursive Templates
- Type-Level Programming
- Generic Programming
- Compile-Time Algorithms
- Static Assertions
- Design Patterns
- Matrix Transformations
- Functional-Style Type Manipulation

---

## Advanced Techniques Used

### Recursive Template Evaluation

The project recursively evaluates game logic during compilation rather than runtime.

### Compile-Time Validation

Illegal moves and invalid board states are detected using:

```cpp
static_assert(...)
