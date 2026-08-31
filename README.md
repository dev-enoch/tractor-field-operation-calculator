# Tractor Field Operation Calculator (C++)

A command-line calculator for tractor-implement field operations. Built for Computer Engineering coursework at University of Maiduguri (UniMaid).

## Versions

| Version | File | Description |
|---------|------|-------------|
| v1.0 | `tractor_calculator.cpp` | Basic single-file calculator |
| v2.0 | `tractor_calculator_v2.cpp` | Added implements, partial coverage, save/load, fancy CLI |
| v3.0 | `v3/` | Full OOP redesign with headers, Makefile, CMake support |

## Features

- **10 Implement Types**: Moldboard Plow, Disc Harrow, Rotary Tiller, Planter/Seeder, Boom Sprayer, Fertilizer Spreader, Ridger, Cultivator, Baler, Custom
- **Partial Field Coverage**: Calculate costs for covering a percentage of the field
- **Save/Load System**: Persist operations to file and reload them later
- **Comparison Mode**: Compare two operations side by side with cost recommendations
- **Fancy CLI**: ANSI colors, boxed output, formatted tables, timestamps

## v3.0 Architecture

```
v3/
├── include/
│   ├── Implement.h      # Enum + registry for implement types
│   ├── Field.h          # Field dimensions class
│   ├── Calculator.h     # Computation engine + result display
│   ├── Storage.h        # Save/load to file
│   └── CLI.h            # User interface controller
├── src/
│   ├── main.cpp         # Entry point
│   ├── CLI.cpp          # Menu, input handling, display
│   ├── Calculator.cpp   # Field capacity, cost calculations
│   ├── Storage.cpp      # File I/O for saved operations
│   ├── Implement.cpp    # Implement registry (singleton)
│   └── Field.cpp        # Field area calculations
├── Makefile             # GNU Make build
└── CMakeLists.txt       # CMake build
```

### Design Improvements in v3
- **OOP**: Classes for Field, Calculator, Storage, CLI instead of loose structs
- **Enum class**: Type-safe implement selection instead of int indices
- **Singleton registry**: Implement specs managed in one place
- **Separation of concerns**: Input, computation, storage, and display are isolated
- **Better validation**: Input bounds checking with error recovery
- **Build system**: Both Makefile and CMakeLists.txt for flexibility

## Calculations

- Theoretical Field Capacity = (Width x Speed) / 10
- Effective Field Capacity = TFC x (efficiency / 100)
- Total Time = Covered Area / Effective Capacity
- Total Passes = ceil(Field Width / (Implement Width - Overlap))
- Fuel Cost = Fuel Rate x Time x Fuel Price
- Labor Cost = Labor Rate x Time
- Total Cost = Fuel Cost + Labor Cost
- Cost per Hectare = Total Cost / Covered Area

## Building

### Using Make (v3)
```bash
cd v3
make
./tractor_calculator
```

### Using CMake (v3)
```bash
cd v3
mkdir build && cd build
cmake ..
make
./tractor_calculator
```

### Direct compilation (v1 / v2)
```bash
g++ -o tractor_calculator tractor_calculator_v2.cpp -Wall
./tractor_calculator
```

## Author

Enoch Philip Dibal - Computer Engineering, University of Maiduguri
- GitHub: [@dev-enoch](https://github.com/dev-enoch)
- Portfolio: [pde-enochphilip.vercel.app](https://pde-enochphilip.vercel.app)

## License

MIT License - see [LICENSE](LICENSE)
