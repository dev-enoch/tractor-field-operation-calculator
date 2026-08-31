# Tractor Field Operation Calculator (C++)

A command-line calculator for tractor-implement field operations. Built for Computer Engineering coursework at University of Maiduguri (UniMaid).

## Features

- **Multiple Implement Types**: Moldboard Plow, Disc Harrow, Rotary Tiller, Planter/Seeder, Boom Sprayer, Fertilizer Spreader, Ridger, Cultivator, Baler, and Custom
- **Partial Field Coverage**: Calculate costs for covering a percentage of the field
- **Save/Load System**: Persist operations to file and reload them later
- **Comparison Mode**: Compare two operations side by side with cost recommendations
- **Fancy CLI**: ANSI colors, boxed output, formatted tables, timestamps

## Calculations

- Theoretical Field Capacity = (Width x Speed) / 10
- Effective Field Capacity = TFC x (efficiency / 100)
- Total Time = Covered Area / Effective Capacity
- Total Passes = ceil(Field Width / (Implement Width - Overlap))
- Fuel Cost = Fuel Rate x Time x Fuel Price
- Labor Cost = Labor Rate x Time
- Total Cost = Fuel Cost + Labor Cost
- Cost per Hectare = Total Cost / Covered Area

## Usage

```bash
g++ -o tractor_calculator tractor_calculator_v2.cpp -Wall
./tractor_calculator
```

## Author

Enoch Philip Dibal - Computer Engineering, University of Maiduguri
