# Sustainable Transport & Carbon Footprint Calculator

## Group 5 — C Programming Project

A menu-driven C application that estimates the carbon dioxide (CO₂) emissions associated with different modes of transport. The program helps users understand how everyday travel choices contribute to their carbon footprint and compares the selected journey with lower-carbon alternatives.

---

## 1. Problem Addressed

Daily journeys such as travelling to college, work, markets, or other locations may appear insignificant when considered individually. However, when the same journey is repeated several times every week, its annual carbon footprint can become substantial.

People generally understand that some modes of transport produce more emissions than others, but they may not know the approximate CO₂ impact of their own travel habits.

This project addresses that problem by providing a simple calculator where users can enter their travel information and obtain estimated weekly, monthly, and yearly CO₂ emissions.

---

## 2. Objective

The main objectives of the project are to:

- Estimate CO₂ emissions from everyday transportation.
- Compare different modes of transport.
- Demonstrate how repeated journeys affect annual emissions.
- Show the environmental benefit of vehicle sharing and lower-carbon transport.
- Provide personalised lower-carbon alternatives.
- Increase awareness about sustainable transportation.
- Apply C programming concepts to a real environmental problem.

---

## 3. Main Features

The program provides:

- Menu-driven user interface
- Multiple transport modes
- Distance-based CO₂ calculation
- Weekly, monthly, and yearly emission estimates
- Passenger-sharing calculations for private vehicles
- Separate handling of vehicle-km and passenger-km emission factors
- Multiple-trip support
- Total carbon-footprint calculation
- Personalised lower-carbon alternatives
- Estimated annual CO₂ savings
- Input validation
- Dataset information
- SDG information
- Text-file report generation

---

## 4. Transport Modes

The calculator currently supports:

1. Walking
2. Bicycle
3. Petrol Car
4. Diesel Car
5. CNG Car
6. Petrol Two-Wheeler
7. Electric Scooter
8. CNG Auto-Rickshaw
9. City Bus
10. Metro
11. Train
12. Flight

Walking and cycling are treated as having zero operational CO₂ emissions in this calculator.

---

## 5. Dataset / Emission Factors

The following representative emission factors are used:

| Transport Mode | Emission Factor | Basis |
|---|---:|---|
| Walking | 0.000000 | Zero operational CO₂ |
| Bicycle | 0.000000 | Zero operational CO₂ |
| Petrol Car | 0.140000 kg CO₂/km | Vehicle-km |
| Diesel Car | 0.126000 kg CO₂/km | Vehicle-km |
| CNG Car | 0.068000 kg CO₂/km | Vehicle-km |
| Petrol Two-Wheeler | 0.038700 kg CO₂/km | Vehicle-km |
| Electric Scooter | 0.025300 kg CO₂/km | Vehicle-km |
| CNG Auto-Rickshaw | 0.107680 kg CO₂/km | Vehicle-km |
| City Bus | 0.015161 kg CO₂/km | Passenger-km |
| Metro | 0.018200 kg CO₂/km | Passenger-km |
| Train | 0.007837 kg CO₂/km | Passenger-km |
| Flight | 0.121000 kg CO₂/km | Passenger-km |

These values are representative estimates intended for educational comparison. Actual emissions can vary depending on vehicle efficiency, fuel quality, occupancy, traffic, electricity source, route, operating conditions, and other factors.

---

## 6. Calculation Methodology

For a private/shared vehicle whose emission factor is expressed per vehicle-kilometre:

**CO₂ per trip = (Distance × Emission Factor) / Number of Passengers**

For public transport where the factor is already expressed per passenger-kilometre:

**CO₂ per trip = Distance × Emission Factor**

The passenger count is not applied again to passenger-km factors because occupancy is already represented in the factor.

The program then calculates:

**Weekly CO₂ = CO₂ per trip × Trips per week**

**Yearly CO₂ = Weekly CO₂ × 52**

**Monthly CO₂ = Yearly CO₂ / 12**

---

## 7. Example

Consider a student travelling alone by petrol car:

- Distance per trip: **12 km**
- Trips per week: **10**
- Passengers: **1**
- Petrol car emission factor: **0.140 kg CO₂/vehicle-km**

### Calculation

CO₂ per trip:

`12 × 0.140 = 1.680 kg CO₂`

Weekly CO₂:

`1.680 × 10 = 16.800 kg CO₂`

Yearly CO₂:

`16.800 × 52 = 873.600 kg CO₂`

Monthly CO₂:

`873.600 / 12 = 72.800 kg CO₂`

### Program Output

```text
Mode                : Petrol car
Distance / trip     : 12.00 km
Trips / week        : 10
Passengers sharing  : 1
Emission factor     : 0.140000 kg CO2/vehicle-km

CO2 / trip          : 1.680 kg
CO2 / week          : 16.800 kg
CO2 / month         : 72.800 kg
CO2 / year          : 873.600 kg
```

The program also provides lower-carbon alternatives and estimates the possible annual CO₂ savings.

---

## 8. How to Compile and Run

### Requirements

- GCC compiler or another standard C compiler
- Windows, Linux, or macOS terminal
- VS Code is optional

### Compile

```bash
gcc carbon_footprint_calculator.c -o carbon_footprint_calculator
```

### Run on Windows

```bash
.\carbon_footprint_calculator.exe
```

### Run on Linux/macOS

```bash
./carbon_footprint_calculator
```

---

## 9. Program Menu

The application provides the following main menu:

```text
MAIN MENU

1. Add a trip and calculate CO2
2. View total footprint
3. View dataset information
4. Save report to text file
5. About project / SDG mapping
6. Exit
```

This allows the user to perform multiple calculations during the same execution of the program.

---

## 10. C Programming Concepts Used

The project demonstrates several fundamental C programming concepts:

- Variables and data types
- Structures
- Arrays
- Functions
- Conditional statements
- Loops
- User input and output
- Mathematical calculations
- Input validation
- Enumerated/type-based data organisation
- File handling
- Formatted output
- Modular programming

---

## 11. File Handling

The program includes a feature to save calculated results to a text file.

This allows the user to maintain a simple report of the calculated travel footprint and demonstrates practical use of C file-handling operations.

---

## 12. Error Handling and Validation

The program performs input validation to reduce invalid calculations.

Examples include checking:

- Transport-mode selection
- Travel distance
- Number of weekly trips
- Passenger count where applicable
- Main-menu selections

During development, a compilation issue was also encountered when VS Code Code Runner attempted to compile only a selected section of the program into `tempCodeRunnerFile.c`.

Example error:

```text
error: unknown type name 'FactorBasis'
```

The issue was resolved by compiling the complete source file so that all required type definitions and declarations were included.

---

## 13. Sustainable Development Goal (SDG) Mapping

The project is related to the following United Nations Sustainable Development Goals:

### SDG 11 — Sustainable Cities and Communities

The calculator encourages awareness of sustainable urban transportation and allows users to compare different travel choices.

### SDG 12 — Responsible Consumption and Production

The project helps users understand the environmental impact associated with their personal transportation choices and promotes more responsible decision-making.

### SDG 13 — Climate Action

Transportation contributes to greenhouse-gas emissions. By making estimated travel emissions visible and showing lower-carbon alternatives, the project promotes awareness of actions that can reduce personal transport-related emissions.

---

## 14. Limitations

The calculator provides estimates rather than certified measurements.

Current limitations include:

- Different models of the same vehicle can have different fuel efficiencies.
- Traffic and driving behaviour are not considered.
- Some transport emission factors are based on representative datasets.
- Metro emissions vary between cities and electricity sources.
- Vehicle and battery manufacturing emissions are outside the current system boundary.
- The yearly calculation assumes 52 weeks of repeated travel.
- College holidays and semester breaks are not automatically excluded.
- Electric-vehicle emissions vary with electricity generation and charging conditions.

---

## 15. Future Scope

Possible future improvements include:

- Allowing users to enter actual vehicle mileage
- Route-distance calculation using map services
- College-calendar integration
- Comparison of complete travel scenarios
- Additional transport modes
- Improved datasets
- Graphical representation of emissions
- Campus-level anonymous transport analysis
- Graphical/web interface connected with the calculation system

---

## 16. Project Team

**Group 5**

| Student Name | SAP ID | Enrollment Number | SOCS Batch |
|---|---:|---:|---:|
| Mohammad Uzair | 590037512 | 26010101655 | 29 |
| Shaurya Bhaguna | 590037312 | 26010101022 | 29 |
| Akshit Rawat | 590037428 | 26010102538 | 29 |
| Devansh Chauhan | 590037314 | 26010101517 | 29 |

---

## 17. References / Data Sources

The project uses representative transportation-emission information based on sources referenced during project research, including:

- India GHG Program — India Specific Road Transport Emission Factors
- India GHG Program — Rail Transport Emission Factors
- India GHG Program — Air Transport Emission Factors
- Central Electricity Authority — CO₂ Baseline Database for the Indian Power Sector
- Central Electricity Authority — Annual Report
- Ministry of Heavy Industries — PM E-DRIVE technical information
- Research literature related to electric-vehicle energy consumption in India
- NITI Aayog transport modelling and methodology material

The values used by this project are intended for **educational estimation and comparison**, not certified measurement of a specific vehicle or journey.

---

## 18. Conclusion

The Sustainable Transport and Carbon Footprint Calculator demonstrates how C programming can be applied to a real environmental problem.

By converting everyday travel information into understandable CO₂ estimates, the program makes the impact of repeated journeys more visible and allows users to compare their current travel choices with potentially lower-carbon alternatives.

**Small travel choices may appear insignificant individually, but repeated over time, their environmental impact can become substantial.**
