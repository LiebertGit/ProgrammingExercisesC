# ProgrammingExercisesC

Personal C practice repository (challenge-based exercises).  
This repo is being revived alongside an Applied AI learning plan.

## Structure

```text
ProgrammingExercisesC/
├── README.md
├── .gitignore
├── challenges/
│   ├── 01_mergesort/
│   ├── 02_numerical_derivation/
│   ├── ...
│   └── 14_generic_sort/
└── bin/                  # local build output (not tracked)
```

## Build / run

Compile into `bin/` to keep source folders clean:

```bash
mkdir -p bin
gcc -Wall -Wextra -O2 challenges/01_mergesort/c1_mergesort.c -o bin/c1_mergesort
./bin/c1_mergesort
```

For challenges with multiple source files or headers, compile from inside the challenge folder or pass all needed `.c` files.

## Notes

- `bin/` is ignored by git (compiled binaries should not be committed).
- Each challenge folder may contain experiments/WIP files; cleanup happens gradually as challenges are revisited.
