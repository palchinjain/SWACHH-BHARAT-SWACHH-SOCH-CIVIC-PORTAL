#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 50

// Structure 1: Swachh Bharat (Cleanliness & Fee Module)
struct CleanlinessRecord {
    int id;
    char citizenName[50];
    char area[50];
    int wasteType; // 1: Wet, 2: Dry, 3: E-Waste
    float weight;
    float serviceFee;
};

// Structure 2: Swachh Soch (Rights, Anti-Discrimination & Women's Safety)
struct SocialSafetyReport {
    int reportId;
    char reporterName[50];
    char reportType[40]; // "Discrimination" or "Women Safety"
    char location[50];
    char description[200];
};

// Arrays of Structures & Record Counters
struct CleanlinessRecord wasteRecords[MAX_RECORDS];
int wasteCount = 0;

struct SocialSafetyReport safetyReports[MAX_RECORDS];
int reportCount = 0;

// Function Prototypes
void clearInputBuffer();
void swachhBharatMenu();
void registerWastePickup();
void viewWasteRecords();
float calculateFee(int type, float weight);

void swachhSochMenu();
void viewRightsAndAwareness();
void womensSafetyHelpline();
void logSocialOrSafetyReport(const char *type);
void viewAllReports();
void takeCivicPledge();

int main() {
    int choice;

    while (1) {
        printf("\n============================================================\n");
        printf("        SWACHH BHARAT, SWACHH SOCH - CIVIC PORTAL\n");
        printf("   (Cleanliness | Equal Rights | Anti-Discrimination | Safety)\n");
        printf("============================================================\n");
        printf("1. Swachh Bharat (Waste Management & Service Fees)\n");
        printf("2. Swachh Soch (Rights, Anti-Discrimination & Women's Safety)\n");
        printf("3. Take the Swachh Bharat - Swachh Soch Pledge\n");
        printf("4. Exit\n");
        printf("------------------------------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("\nInvalid input! Please enter a number between 1 and 4.\n");
            continue;
        }

        switch (choice) {
            case 1:
                swachhBharatMenu();
                break;
            case 2:
                swachhSochMenu();
                break;
            case 3:
                takeCivicPledge();
                break;
            case 4:
                printf("\nThank you for contributing to a cleaner, safer, and equal India!\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please select between 1 and 4.\n");
        }
    }
    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ==================== SWACHH BHARAT MODULE ====================

void swachhBharatMenu() {
    int choice;
    printf("\n--- SWACHH BHARAT: CLEANLINESS & FEE MODULE ---\n");
    printf("1. Register Waste Pickup & Calculate Fee\n");
    printf("2. View All Cleanliness & Fee Records\n");
    printf("3. Back to Main Menu\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }

    switch (choice) {
        case 1:
            registerWastePickup();
            break;
        case 2:
            viewWasteRecords();
            break;
        case 3:
            return;
        default:
            printf("Invalid option.\n");
    }
}

float calculateFee(int type, float weight) {
    if (type == 1) return weight * 5.0;   // Wet Waste: Rs. 5/kg
    if (type == 2) return weight * 3.0;   // Dry Waste: Rs. 3/kg
    if (type == 3) return weight * 15.0;  // E-Waste: Rs. 15/kg
    return 0.0;
}

void registerWastePickup() {
    if (wasteCount >= MAX_RECORDS) {
        printf("\nRecord limit reached! Cannot add more pickups.\n");
        return;
    }

    struct CleanlinessRecord r;
    r.id = wasteCount + 1;

    clearInputBuffer();
    printf("\n--- Register Waste Pickup (ID: %d) ---\n", r.id);

    printf("Enter Citizen Name: ");
    fgets(r.citizenName, sizeof(r.citizenName), stdin);
    r.citizenName[strcspn(r.citizenName, "\n")] = 0;

    printf("Enter Ward/Area Name: ");
    fgets(r.area, sizeof(r.area), stdin);
    r.area[strcspn(r.area, "\n")] = 0;

    printf("Select Waste Type (1: Wet, 2: Dry, 3: E-Waste): ");
    if (scanf("%d", &r.wasteType) != 1 || r.wasteType < 1 || r.wasteType > 3) {
        clearInputBuffer();
        printf("\nInvalid waste type! Registration cancelled.\n");
        return;
    }

    printf("Enter Weight (in kg): ");
    if (scanf("%f", &r.weight) != 1 || r.weight <= 0) {
        clearInputBuffer();
        printf("\nInvalid weight! Registration cancelled.\n");
        return;
    }

    r.serviceFee = calculateFee(r.wasteType, r.weight);

    // Save record into the array of structures
    wasteRecords[wasteCount] = r;
    wasteCount++;

    printf("\n[SUCCESS] Waste Pickup Scheduled! Total Fee: Rs. %.2f\n", r.serviceFee);
}

void viewWasteRecords() {
    if (wasteCount == 0) {
        printf("\nNo waste pickup records found yet.\n");
        return;
    }

    printf("\n------------------------------------------------------------------------\n");
    printf("%-5s %-18s %-15s %-10s %-8s %-10s\n", "ID", "Name", "Area", "Type", "Wt(kg)", "Fee(Rs)");
    printf("------------------------------------------------------------------------\n");

    for (int i = 0; i < wasteCount; i++) {
        char *typeStr = (wasteRecords[i].wasteType == 1) ? "Wet" :
                        (wasteRecords[i].wasteType == 2) ? "Dry" : "E-Waste";

        printf("%-5d %-18s %-15s %-10s %-8.2f %-10.2f\n",
               wasteRecords[i].id,
               wasteRecords[i].citizenName,
               wasteRecords[i].area,
               typeStr,
               wasteRecords[i].weight,
               wasteRecords[i].serviceFee);
    }
    printf("------------------------------------------------------------------------\n");
}

// ==================== SWACHH SOCH MODULE ====================

void swachhSochMenu() {
    int choice;
    printf("\n--- SWACHH SOCH: RIGHTS, EQUALITY & WOMEN'S SAFETY ---\n");
    printf("1. Know Your Rights & Anti-Discrimination Laws\n");
    printf("2. Women's Safety Helplines & Legal Protections\n");
    printf("3. Report Discrimination / Worker Mistreatment\n");
    printf("4. Report Unsafe Area (Poor Lighting / Harassment) for Women\n");
    printf("5. View All Social & Safety Reports\n");
    printf("6. Back to Main Menu\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }

    switch (choice) {
        case 1:
            viewRightsAndAwareness();
            break;
        case 2:
            womensSafetyHelpline();
            break;
        case 3:
            logSocialOrSafetyReport("Discrimination");
            break;
        case 4:
            logSocialOrSafetyReport("Women Safety");
            break;
        case 5:
            viewAllReports();
            break;
        case 6:
            return;
        default:
            printf("Invalid choice.\n");
    }
}

void viewRightsAndAwareness() {
    printf("\n================ SWACHH SOCH: EQUALITY & RIGHTS ================\n");
    printf("* Article 14 (Right to Equality): Equal protection of laws for\n");
    printf("  every citizen regardless of background or occupation.\n");
    printf("* Article 15 (Prohibition of Discrimination): No discrimination\n");
    printf("  based on religion, race, caste, sex, or place of birth.\n");
    printf("* Article 17 (Abolition of Untouchability): Any form of social\n");
    printf("  exclusion is strictly illegal and punishable.\n");
    printf("* Dignity of Sanitation Workers: Safai Mitras are frontline\n");
    printf("  heroes; respect and safety gear are their fundamental rights.\n");
    printf("================================================================\n");
}

void womensSafetyHelpline() {
    printf("\n=========== WOMEN'S SAFETY: HELPLINES & PROTECTIONS ============\n");
    printf("* National Emergency Number : 112\n");
    printf("* Women Helpline (All India): 1091 / 181\n");
    printf("* Police Control Room       : 100\n");
    printf("* Cyber Crime Helpline      : 1930\n");
    printf("----------------------------------------------------------------\n");
    printf("Key Legal Protections:\n");
    printf("* POSH Act (2013): Protection against workplace harassment.\n");
    printf("* Zero FIR Right: Can file an FIR at any police station\n");
    printf("  regardless of where the incident occurred.\n");
    printf("================================================================\n");
}

void logSocialOrSafetyReport(const char *type) {
    if (reportCount >= MAX_RECORDS) {
        printf("\nReport storage full! Cannot add more reports.\n");
        return;
    }

    struct SocialSafetyReport s;
    s.reportId = reportCount + 1;
    strcpy(s.reportType, type);

    clearInputBuffer();
    printf("\n--- Log %s Report (ID: %d) ---\n", type, s.reportId);

    printf("Enter Your Name (or type 'Anonymous'): ");
    fgets(s.reporterName, sizeof(s.reporterName), stdin);
    s.reporterName[strcspn(s.reporterName, "\n")] = 0;

    printf("Enter Area/Landmark: ");
    fgets(s.location, sizeof(s.location), stdin);
    s.location[strcspn(s.location, "\n")] = 0;

    printf("Describe the Issue (e.g., broken streetlights, bias, harassment): ");
    fgets(s.description, sizeof(s.description), stdin);
    s.description[strcspn(s.description, "\n")] = 0;

    // Save report into the array of structures
    safetyReports[reportCount] = s;
    reportCount++;

    printf("\n[RECORDED] Your %s report (ID: %d) has been logged for civic review.\n", type, s.reportId);
}

void viewAllReports() {
    if (reportCount == 0) {
        printf("\nNo social or safety reports logged yet.\n");
        return;
    }
