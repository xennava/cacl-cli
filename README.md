# Calculator CLI

<!--toc:start-->
- [Calculator CLI](#calculator-cli)
  - [Features](#features)
  - [Requirements](#requirements)
  - [Build](#build)
    - [Linux](#linux)
    - [Windows](#windows)
<!--toc:end-->

Kalculator sederhana berbasis Command Line Interface (CLI)
yang dibuat menggunakan C++.

## Features

- Penjumlahan
- Pengurangan
- Perkalian
- Pembagian
- Input angka dari terminal

## Requirements

- C++20
- CMake 3.30
- Build generator: Ninja
- C++ compiler (GCC/Clang)

## Build

### Linux

Configure project:

```bash
cmake -B build -S . -G Ninja
```

Build:

```bash
cmake --build build
```

Run:

```bash
./build/cacl
```

### Windows

Configure project:

```powershell
cmake -B build -S . -G Ninja
```

Build:

```powershell
cmake --build build
```

Run:

```powershell
.\build\cacl.exe
```
