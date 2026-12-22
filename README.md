# COVID-19 Contact Tracing & Risk Analysis

A C++17 command-line project that analyzes synthetic contact networks, relationship strengths, mask usage, individual risk scores, and neighborhood-level risk indicators.

> **Disclaimer:** This repository uses synthetic demonstration data and an illustrative scoring formula. It is an educational programming project, not a medical or epidemiological tool.

## Features

- CSV-based input with validation
- Person, relationship, daily contact, and mask-usage data
- Four-day contact network analysis
- Individual risk scoring using age, chronic-condition, relationship, and mask factors
- Neighborhood total and average risk summaries
- Quick Sort implementation for descending score ranking
- Contact list aggregation for positive cases
- Candidate index-case ranking for people marked both as positive and as arriving from outside

## Project structure

```text
CovidRiskAnalysis/
├── data/
├── include/covid/
├── src/
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Build

Requires a C++17 compiler and CMake 3.16+.

```bash
cmake -S . -B build
cmake --build build --config Release
```

Run from the project root so the default `data` directory is found:

```bash
./build/CovidRiskAnalysis
```

On Windows with a Visual Studio CMake generator, the executable may be under:

```powershell
.\build\Release\CovidRiskAnalysis.exe
```

You can also pass a custom data directory:

```bash
.\build\Release\CovidRiskAnalysis.exe .\data
```

## Input files

- `people.csv`: person attributes
- `relationships.csv`: N x N relationship-strength matrix (0-3)
- `contacts_day1.csv` ... `contacts_day4.csv`: N x N daily contact matrices (0 or 1)
- `mask_usage.csv`: one row per person and four daily mask-use values (0 or 1)

Matrix files include row and column IDs to ensure that data ordering is validated.

## Illustrative scoring model

- Relationship factors: 0 → 1.0, 1 → 1.2, 2 → 1.5, 3 → 1.9
- Mask factor: mask used → 1.0, not used → 3.0
- Age factors: 0-5 → 0.2, 6-20 → 0.5, 21-55 → 1.0, 56-75 → 1.7, 76+ → 2.0
- Chronic condition factor: present → 1.7, absent → 1.0

The individual score is calculated by summing the person's weighted daily interactions and multiplying by age and chronic-condition factors. These weights are assumptions retained and clarified from the original educational project; they are not validated clinical coefficients.

## Data

The included 50-person dataset is randomly generated with a fixed seed. All names and records are fictional.
