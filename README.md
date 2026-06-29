# my-ls

A small C implementation of a simple `ls`-style directory listing tool.

## Overview

This project is a personal learning exercise that supports basic listing behavior for directories, including hidden files and long-format output.

## Features

- List directory contents
- Show hidden files with `-a`
- Show long-format details with `-l`
- Build with CMake

## Build

From the project root:

```bash
cmake -S . -B build
cmake --build build
```

## Usage

```bash
./build/my-ls.exe
./build/my-ls.exe -a
./build/my-ls.exe -al
```

## Notes

This project is personal and not intended for production use. It is designed to support both Windows and Linux environments, with Windows testing completed and Linux support not yet verified.
