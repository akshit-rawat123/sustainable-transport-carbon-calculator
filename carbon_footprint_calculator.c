#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TRIPS 20
#define MAX_NAME 64
#define WEEKS_PER_YEAR 52.0

typedef enum { VEHICLE_KM = 0, PASSENGER_KM = 1, ZERO_EMISSION = 2 } FactorBasis;

typedef struct {
    int id;
    const char *name;
    double factor;              /* kg CO2 per vehicle-km or passenger-km */
    FactorBasis basis;
} TransportMode;

typedef struct {
    TransportMode mode;
    double distanceKm;          /* one-way / one trip distance */
    int tripsPerWeek;
    int passengers;             /* used only for vehicle-km modes */
    double oneTripCO2;
    double weeklyCO2;
    double monthlyCO2;
    double yearlyCO2;
} Trip;

static const TransportMode MODES[] = {
    {1,  "Walking",             0.000000, ZERO_EMISSION},
    {2,  "Bicycle",             0.000000, ZERO_EMISSION},
    {3,  "Petrol car",          0.140000, VEHICLE_KM},
    {4,  "Diesel car",          0.126000, VEHICLE_KM},
    {5,  "CNG car",             0.068000, VEHICLE_KM},
    {6,  "Petrol two-wheeler",  0.038700, VEHICLE_KM},
    {7,  "Electric scooter",    0.025300, VEHICLE_KM},
    {8,  "CNG auto-rickshaw",   0.107680, VEHICLE_KM},
    {9,  "City bus",            0.015161, PASSENGER_KM},
    {10, "Metro",               0.018200, PASSENGER_KM},
    {11, "Train",               0.007837, PASSENGER_KM},
    {12, "Flight",              0.121000, PASSENGER_KM}
};

static const int MODE_COUNT = (int)(sizeof(MODES) / sizeof(MODES[0]));

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int readIntRange(const char *prompt, int min, int max) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= min && value <= max) {
            clearInputBuffer();
            return value;
        }
        printf("Invalid input. Enter a whole number from %d to %d.\n", min, max);
        clearInputBuffer();
    }
}

double readPositiveDouble(const char *prompt) {
    double value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf", &value) == 1 && value > 0.0) {
            clearInputBuffer();
            return value;
        }
        printf("Invalid input. Enter a number greater than 0.\n");
        clearInputBuffer();
    }
}

const TransportMode *getModeById(int id) {
    for (int i = 0; i < MODE_COUNT; i++) {
        if (MODES[i].id == id) return &MODES[i];
    }
    return NULL;
}

const char *basisText(FactorBasis basis) {
    if (basis == VEHICLE_KM) return "vehicle-km";
    if (basis == PASSENGER_KM) return "passenger-km";
    return "zero operational CO2";
}

void printModes(void) {
    printf("\nAVAILABLE TRANSPORT MODES\n");
    printf("---------------------------------------------------------------\n");
    printf("%-3s %-23s %-14s %s\n", "No", "Mode", "kg CO2/km", "Basis");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < MODE_COUNT; i++) {
        printf("%-3d %-23s %-14.6f %s\n",
               MODES[i].id, MODES[i].name, MODES[i].factor,
               basisText(MODES[i].basis));
    }
    printf("---------------------------------------------------------------\n");
}

void calculateTrip(Trip *trip) {
    if (trip->mode.basis == ZERO_EMISSION) {
        trip->oneTripCO2 = 0.0;
    } else if (trip->mode.basis == VEHICLE_KM) {
        /* Vehicle-level factor is shared among passengers. */
        trip->oneTripCO2 = trip->distanceKm * trip->mode.factor / trip->passengers;
    } else {
        /* Public transport/flight factor is already per passenger-km. */
        trip->oneTripCO2 = trip->distanceKm * trip->mode.factor;
    }

    trip->weeklyCO2 = trip->oneTripCO2 * trip->tripsPerWeek;
    trip->yearlyCO2 = trip->weeklyCO2 * WEEKS_PER_YEAR;
    trip->monthlyCO2 = trip->yearlyCO2 / 12.0;
}

double weeklyForAlternative(const TransportMode *mode, double distance, int trips, int passengers) {
    double oneTrip;
    if (mode->basis == ZERO_EMISSION) oneTrip = 0.0;
    else if (mode->basis == VEHICLE_KM) oneTrip = distance * mode->factor / passengers;
    else oneTrip = distance * mode->factor;
    return oneTrip * trips;
}

void printSuggestions(const Trip *trip) {
    printf("\nPERSONALISED LOWER-CARBON OPTIONS\n");
    printf("---------------------------------------------------------------\n");

    if (trip->weeklyCO2 <= 0.000001) {
        printf("Your selected mode has 0 operational CO2 in this calculator.\n");
        printf("Keep using active travel where it is safe and practical.\n");
        return;
    }

    int shown = 0;
    for (int i = 0; i < MODE_COUNT && shown < 4; i++) {
        const TransportMode *alt = &MODES[i];
        if (alt->id == trip->mode.id || alt->id == 12) continue;

        int altPassengers = 1;
        double altWeekly = weeklyForAlternative(alt, trip->distanceKm, trip->tripsPerWeek, altPassengers);
        if (altWeekly + 0.000001 < trip->weeklyCO2) {
            double savedYear = (trip->weeklyCO2 - altWeekly) * WEEKS_PER_YEAR;
            printf("%-23s -> %8.3f kg/week | saves about %8.1f kg/year\n",
                   alt->name, altWeekly, savedYear);
            shown++;
        }
    }

    if (trip->mode.basis == VEHICLE_KM && trip->passengers == 1) {
        double carpoolWeekly = weeklyForAlternative(&trip->mode, trip->distanceKm,
                                                     trip->tripsPerWeek, 2);
        double savedYear = (trip->weeklyCO2 - carpoolWeekly) * WEEKS_PER_YEAR;
        if (savedYear > 0) {
            printf("%-23s -> %8.3f kg/week | saves about %8.1f kg/year\n",
                   "Share with 2 people", carpoolWeekly, savedYear);
        }
    }

    if (shown == 0 && !(trip->mode.basis == VEHICLE_KM && trip->passengers == 1)) {
        printf("No clearly lower operational-emission option found in the dataset.\n");
    }
}

Trip inputTrip(void) {
    Trip trip;
    memset(&trip, 0, sizeof(trip));

    printModes();
    int modeId = readIntRange("Choose transport mode (1-12): ", 1, 12);
    const TransportMode *selected = getModeById(modeId);
    trip.mode = *selected;
    trip.distanceKm = readPositiveDouble("Distance for ONE trip in km: ");
    trip.tripsPerWeek = readIntRange("Number of these trips per week (1-100): ", 1, 100);

    if (trip.mode.basis == VEHICLE_KM) {
        trip.passengers = readIntRange("People sharing the vehicle, including you (1-20): ", 1, 20);
    } else {
        trip.passengers = 1; /* Factor already represents one passenger. */
    }

    calculateTrip(&trip);
    return trip;
}

void printTripResult(const Trip *trip, int number) {
    printf("\n===================== TRIP %d RESULT =====================\n", number);
    printf("Mode                 : %s\n", trip->mode.name);
    printf("Distance / trip      : %.2f km\n", trip->distanceKm);
    printf("Trips / week         : %d\n", trip->tripsPerWeek);
    if (trip->mode.basis == VEHICLE_KM)
        printf("Passengers sharing   : %d\n", trip->passengers);
    printf("Emission factor      : %.6f kg CO2/%s\n", trip->mode.factor,
           trip->mode.basis == PASSENGER_KM ? "passenger-km" : "vehicle-km");
    printf("CO2 / trip           : %.3f kg\n", trip->oneTripCO2);
    printf("CO2 / week           : %.3f kg\n", trip->weeklyCO2);
    printf("CO2 / month          : %.3f kg\n", trip->monthlyCO2);
    printf("CO2 / year           : %.3f kg\n", trip->yearlyCO2);
    printf("==========================================================\n");
    printSuggestions(trip);
}

void saveReport(const Trip trips[], int count) {
    FILE *fp = fopen("carbon_report.txt", "w");
    if (!fp) {
        printf("\nWarning: could not create carbon_report.txt\n");
        return;
    }

    double totalW = 0, totalM = 0, totalY = 0;
    fprintf(fp, "SUSTAINABLE TRANSPORT & CARBON FOOTPRINT CALCULATOR\n");
    fprintf(fp, "Group 5 - Project Report Generated by C Program\n\n");

    for (int i = 0; i < count; i++) {
        const Trip *t = &trips[i];
        fprintf(fp, "Trip %d\n", i + 1);
        fprintf(fp, "Mode: %s\n", t->mode.name);
        fprintf(fp, "Distance: %.2f km/trip\n", t->distanceKm);
        fprintf(fp, "Trips/week: %d\n", t->tripsPerWeek);
        if (t->mode.basis == VEHICLE_KM) fprintf(fp, "Passengers: %d\n", t->passengers);
        fprintf(fp, "Weekly CO2: %.3f kg\n", t->weeklyCO2);
        fprintf(fp, "Monthly CO2: %.3f kg\n", t->monthlyCO2);
        fprintf(fp, "Yearly CO2: %.3f kg\n\n", t->yearlyCO2);
        totalW += t->weeklyCO2;
        totalM += t->monthlyCO2;
        totalY += t->yearlyCO2;
    }

    fprintf(fp, "TOTAL FOOTPRINT\n");
    fprintf(fp, "Weekly: %.3f kg CO2\n", totalW);
    fprintf(fp, "Monthly: %.3f kg CO2\n", totalM);
    fprintf(fp, "Yearly: %.3f kg CO2\n", totalY);
    fprintf(fp, "\nNote: Educational estimate using representative emission factors.\n");
    fclose(fp);
    printf("\nReport saved successfully as carbon_report.txt\n");
}

void showDatasetInfo(void) {
    printf("\nDATASET INFORMATION\n");
    printf("Representative transport emission factors used by Group 5.\n");
    printf("Vehicle-km factors are divided among people sharing that vehicle.\n");
    printf("Passenger-km factors are NOT divided by passenger count again.\n");
    printModes();
    printf("Sources documented in the project presentation include India GHG Program,\n");
    printf("Central Electricity Authority and PM E-DRIVE technical specifications.\n");
}

void showAbout(void) {
    printf("\nABOUT THE PROJECT\n");
    printf("Sustainable Transport and Carbon Footprint Calculator\n");
    printf("Group 5\n");
    printf("Members: Mohammad Uzair, Shaurya Bhaguna, Akshit Rawat, Devansh Chauhan\n");
    printf("Purpose: Make the CO2 impact of repeated travel choices visible and compare\n");
    printf("lower-emission alternatives using the same distance and frequency.\n");
    printf("SDG mapping: SDG 11 (Sustainable Cities), SDG 12 (Responsible Consumption),\n");
    printf("and SDG 13 (Climate Action).\n");
}

int main(void) {
    Trip trips[MAX_TRIPS];
    int tripCount = 0;

    printf("===============================================================\n");
    printf("   SUSTAINABLE TRANSPORT & CARBON FOOTPRINT CALCULATOR\n");
    printf("                         GROUP 5\n");
    printf("===============================================================\n");

    while (1) {
        printf("\nMAIN MENU\n");
        printf("1. Add a trip and calculate CO2\n");
        printf("2. View total footprint\n");
        printf("3. View dataset information\n");
        printf("4. Save report to text file\n");
        printf("5. About project / SDG mapping\n");
        printf("6. Exit\n");

        int choice = readIntRange("Choose an option (1-6): ", 1, 6);

        if (choice == 1) {
            if (tripCount >= MAX_TRIPS) {
                printf("Maximum of %d trips reached.\n", MAX_TRIPS);
                continue;
            }
            trips[tripCount] = inputTrip();
            tripCount++;
            printTripResult(&trips[tripCount - 1], tripCount);
        } else if (choice == 2) {
            if (tripCount == 0) {
                printf("\nNo trips added yet. Choose option 1 first.\n");
                continue;
            }
            double weekly = 0, monthly = 0, yearly = 0;
            printf("\nYOUR RECORDED TRIPS\n");
            printf("---------------------------------------------------------------------\n");
            printf("%-3s %-22s %10s %12s %12s\n", "#", "Mode", "km/trip", "kg/week", "kg/year");
            printf("---------------------------------------------------------------------\n");
            for (int i = 0; i < tripCount; i++) {
                printf("%-3d %-22s %10.2f %12.3f %12.3f\n", i + 1, trips[i].mode.name,
                       trips[i].distanceKm, trips[i].weeklyCO2, trips[i].yearlyCO2);
                weekly += trips[i].weeklyCO2;
                monthly += trips[i].monthlyCO2;
                yearly += trips[i].yearlyCO2;
            }
            printf("---------------------------------------------------------------------\n");
            printf("TOTAL: %.3f kg/week | %.3f kg/month | %.3f kg/year\n", weekly, monthly, yearly);
        } else if (choice == 3) {
            showDatasetInfo();
        } else if (choice == 4) {
            if (tripCount == 0) printf("\nAdd at least one trip before saving a report.\n");
            else saveReport(trips, tripCount);
        } else if (choice == 5) {
            showAbout();
        } else {
            printf("\nThank you. Travel choices look small per trip, but repetition adds up.\n");
            break;
        }
    }

    return 0;
}
