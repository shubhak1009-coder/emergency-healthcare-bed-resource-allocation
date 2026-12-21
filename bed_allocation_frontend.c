#include <stdio.h>
#include <string.h>

#define MAX_HF 50
#define INITIAL_HF 6
#define MAX_PATIENTS 100
#define DATA_FILE "hospital_data.dat"

// 1. Data structure for Hospitals
struct HF {
    int id;
    char name[40];
    char type[25];       // Multi-Specialty, District, CHC, PHC
    int icuBeds;         // For Critical (8-10)
    int generalBeds;     // For Serious & Moderate (4-7)
    int observationBeds; // For Mild (1-3)
    int oxygenCylinders; // Needed for Critical & Serious
    int ventilators;     // Needed for Critical
};

// 2. Data structure for Patients
struct Patient {
    int id;
    char name[40];
    char condition[40];
    int severity;        // 1 to 10
    int hfIndex;         // Array index of assigned hospital
    int bedType;         // 1 = ICU, 2 = General, 3 = Observation
    int usedOxygen;      // 1 = Yes, 0 = No
    int usedVentilator;  // 1 = Yes, 0 = No
    int isAdmitted;      // 1 = Admitted, 0 = Discharged
};

struct HF hf[MAX_HF];
struct Patient patients[MAX_PATIENTS];
int hfCount = 0;
int patientCount = 0;

// Function prototypes
void setupHF();
void saveData();
void loadData();
void exportToHTML();

// --- SIMPLE .DAT FILE STORAGE ---
void saveData() {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("[ERROR] Could not save data to %s\n", DATA_FILE);
        return;
    }

    // Write counts and arrays in exact order
    fwrite(&hfCount, sizeof(int), 1, fp);
    fwrite(hf, sizeof(struct HF), hfCount, fp);
    fwrite(&patientCount, sizeof(int), 1, fp);
    fwrite(patients, sizeof(struct Patient), patientCount, fp);

    fclose(fp);
}

void loadData() {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        // First time running: file doesn't exist yet, so load defaults
        setupHF();
        saveData();
        printf("[INFO] First run detected. Loaded %d default facilities into %s.\n", hfCount, DATA_FILE);
        return;
    }

    // Read counts and arrays back in the exact same order
    fread(&hfCount, sizeof(int), 1, fp);
    fread(hf, sizeof(struct HF), hfCount, fp);
    fread(&patientCount, sizeof(int), 1, fp);
    fread(patients, sizeof(struct Patient), patientCount, fp);

    fclose(fp);
    printf("[INFO] Loaded %d facilities and %d patient records from %s.\n", hfCount, patientCount, DATA_FILE);
}

// TO LOAD ALREADY REGISTERED HF (only called on first run)
void setupHF() {
    hf[0] = (struct HF){1, "Yashwantrao Chavan Memorial Hospital", "Multi-Specialty",          4, 10,  0, 15, 4};
    hf[1] = (struct HF){2, "Sant Tukaram Nagar (Pimpri)",          "District Hosp",            2, 15,  5, 12, 2};
    hf[2] = (struct HF){3, "Dr. D. Y. Patil Hospital",             "CHC",                      8, 12, 10,  8, 0};
    hf[3] = (struct HF){4, "Relief Camp Clinic",                   "PHC / Clinic",             0,  0, 20,  3, 0};
    hf[4] = (struct HF){5, "Sterling Multispeciality Hospital",    "Multi-Specialty",         12, 10,  8,  5, 1};
    hf[5] = (struct HF){6, "PCMC Bhosari Hospital, Bhosari",       "Civic Secondary Hospital", 3, 12,  5, 10, 3};
    hfCount = INITIAL_HF;
}

// Register new healthcare facilities
void newHF() {
    int registrations;
    printf("\n-----------NEW HEALTHCARE FACILITY REGISTRATION-----------\n");
    printf("Already registered healthcare facilities count: %d\n", hfCount);
    printf("Available facility slots: %d\n", MAX_HF - hfCount);

    if (hfCount >= MAX_HF) {
        printf("No slots left to register new facilities.\n");
        return;
    }

    printf("How many facilities are to be registered? ");
    if (scanf("%d", &registrations) != 1) {
        while (getchar() != '\n'); // Clear bad input
        printf("Invalid number of registrations.\n");
        return;
    }
    if (registrations < 1 || registrations > MAX_HF - hfCount) {
        printf("Enter a number from 1 to %d.\n", MAX_HF - hfCount);
        return;
    }

    for (int i = 0; i < registrations; i++) {
        int index = hfCount;
        hf[index].id = index + 1;

        printf("\n--- Facility %d of %d ---\n", i + 1, registrations);
        printf("Enter the name of the healthcare facility: ");
        scanf(" %39[^\n]", hf[index].name);
        printf("Enter the type of the healthcare facility: ");
        scanf(" %24[^\n]", hf[index].type);
        printf("Enter the number of ICU beds: ");
        scanf("%d", &hf[index].icuBeds);
        printf("Enter the number of General beds: ");
        scanf("%d", &hf[index].generalBeds);
        printf("Enter the number of Observation beds: ");
        scanf("%d", &hf[index].observationBeds);
        printf("Enter the number of Oxygen cylinders: ");
        scanf("%d", &hf[index].oxygenCylinders);
        printf("Enter the number of Ventilators: ");
        scanf("%d", &hf[index].ventilators);

        // Guard against negative counts
        if (hf[index].icuBeds < 0)         hf[index].icuBeds = 0;
        if (hf[index].generalBeds < 0)     hf[index].generalBeds = 0;
        if (hf[index].observationBeds < 0) hf[index].observationBeds = 0;
        if (hf[index].oxygenCylinders < 0) hf[index].oxygenCylinders = 0;
        if (hf[index].ventilators < 0)     hf[index].ventilators = 0;

        hfCount++;
        saveData();      // Save new facility to .dat file
        exportToHTML();  // Update HTML dashboard
        printf("Healthcare Facility '%s' registered and saved with ID %d.\n", hf[index].name, hf[index].id);
    }
}

// Shows all registered facilities
void showHF() {
    printf("\n========================================================================================================\n");
    printf("%-3s | %-40s | %-24s | %-4s | %-7s | %-6s | %-6s | %-5s\n",
           "ID", "Facility Name", "Type", "ICU", "General", "Observ", "Oxygen", "Vent");
    printf("--------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < hfCount; i++) {
        printf("%-3d | %-40s | %-24s | %-4d | %-7d | %-6d | %-6d | %-5d\n",
               hf[i].id,
               hf[i].name,
               hf[i].type,
               hf[i].icuBeds,
               hf[i].generalBeds,
               hf[i].observationBeds,
               hf[i].oxygenCylinders,
               hf[i].ventilators);
    }
    printf("========================================================================================================\n");
}

// Admit patient and auto-allocate bed based on severity
void allocateBed() {
    if (patientCount >= MAX_PATIENTS) {
        printf("\nPatient record limit reached.\n");
        return;
    }

    struct Patient p;
    p.id = patientCount + 1;
    p.usedOxygen = 0;
    p.usedVentilator = 0;
    p.isAdmitted = 0;

    printf("\nEnter Patient Name: ");
    scanf(" %39[^\n]", p.name);

    int condChoice;
    printf("\nSelect Patient Condition:\n");
    printf("1. Severe Trauma / Head Injury     (Severity 9 - Critical)\n");
    printf("2. Cardiac / Breathing Failure     (Severity 10 - Critical)\n");
    printf("3. Deep Fracture / Heavy Bleeding  (Severity 7 - Serious)\n");
    printf("4. Severe Asthma / Poisoning       (Severity 6 - Serious)\n");
    printf("5. High Fever / Dehydration        (Severity 4 - Moderate)\n");
    printf("6. Minor Cuts / Sprain / Fatigue   (Severity 2 - Mild)\n");
    printf("7. Custom Condition & Severity\n");
    printf("Enter choice (1-7): ");
    scanf("%d", &condChoice);

    switch (condChoice) {
        case 1: strcpy(p.condition, "Severe Trauma / Head Injury");    p.severity = 9;  break;
        case 2: strcpy(p.condition, "Cardiac / Breathing Failure");    p.severity = 10; break;
        case 3: strcpy(p.condition, "Deep Fracture / Heavy Bleeding"); p.severity = 7;  break;
        case 4: strcpy(p.condition, "Severe Asthma / Poisoning");      p.severity = 6;  break;
        case 5: strcpy(p.condition, "High Fever / Dehydration");       p.severity = 4;  break;
        case 6: strcpy(p.condition, "Minor Cuts / Sprain");            p.severity = 2;  break;
        case 7:
            printf("Enter Condition Name: ");
            scanf(" %39[^\n]", p.condition);
            printf("Enter Severity Score (1 = Mild to 10 = Critical): ");
            scanf("%d", &p.severity);
            if (p.severity < 1) p.severity = 1;
            if (p.severity > 10) p.severity = 10;
            break;
        default:
            printf("Invalid condition choice.\n");
            return;
    }

    int assignedIdx = -1;

    // CRITICAL (Severity 8 to 10) -> ICU + Ventilator + Oxygen
    if (p.severity >= 8) {
        for (int i = 0; i < hfCount; i++) {
            if (hf[i].icuBeds > 0 && hf[i].ventilators > 0 && hf[i].oxygenCylinders > 0) {
                hf[i].icuBeds--;
                hf[i].ventilators--;
                hf[i].oxygenCylinders--;
                p.bedType = 1;
                p.usedOxygen = 1;
                p.usedVentilator = 1;
                assignedIdx = i;
                break;
            }
        }
    }
    // SERIOUS (Severity 6 to 7) -> General Bed + Oxygen
    else if (p.severity >= 6) {
        for (int i = hfCount - 1; i >= 0; i--) {
            if (hf[i].generalBeds > 0 && hf[i].oxygenCylinders > 0) {
                hf[i].generalBeds--;
                hf[i].oxygenCylinders--;
                p.bedType = 2;
                p.usedOxygen = 1;
                assignedIdx = i;
                break;
            }
        }
    }
    // MODERATE (Severity 4 to 5) -> General Bed
    else if (p.severity >= 4) {
        for (int i = hfCount - 1; i >= 0; i--) {
            if (hf[i].generalBeds > 0) {
                hf[i].generalBeds--;
                p.bedType = 2;
                assignedIdx = i;
                break;
            }
        }
    }
    // MILD (Severity 1 to 3) -> Observation Bed
    else {
        for (int i = hfCount - 1; i >= 0; i--) {
            if (hf[i].observationBeds > 0) {
                hf[i].observationBeds--;
                p.bedType = 3;
                assignedIdx = i;
                break;
            }
        }
    }

    if (assignedIdx == -1) {
        printf("\n[ALERT] No matching beds/equipment currently available for Severity %d!\n", p.severity);
        printf("Action: Put patient on emergency standby or transfer to neighbouring district.\n");
        return;
    }

    p.hfIndex = assignedIdx;
    p.isAdmitted = 1;
    patients[patientCount] = p;
    patientCount++;

    saveData();      // Save updated beds and new patient to .dat file
    exportToHTML();  // Sync HTML dashboard

    printf("\n--- BED ALLOCATED SUCCESSFULLY ---\n");
    printf("Patient ID : %d\n", p.id);
    printf("Name       : %s\n", p.name);
    printf("Condition  : %s (Severity: %d/10)\n", p.condition, p.severity);
    printf("Assigned To: %s (%s)\n", hf[assignedIdx].name, hf[assignedIdx].type);
    if (p.bedType == 1)                      printf("Bed Type   : ICU Bed + Ventilator + Oxygen\n");
    else if (p.bedType == 2 && p.usedOxygen) printf("Bed Type   : Emergency General Bed + Oxygen\n");
    else if (p.bedType == 2)                 printf("Bed Type   : General Ward Bed\n");
    else                                     printf("Bed Type   : Observation / First-Aid Bed\n");
    printf("----------------------------------\n");
}

// View all admitted & discharged patients
void showPatients() {
    if (patientCount == 0) {
        printf("\nNo patients registered yet.\n");
        return;
    }

    printf("\n========================================================================================================\n");
    printf("%-3s | %-25s | %-35s | %-3s | %-40s | %-10s\n",
           "ID", "Patient Name", "Condition", "Sev", "Health Facility", "Status");
    printf("--------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < patientCount; i++) {
        printf("%-3d | %-25s | %-35s | %-3d | %-40s | %-10s\n",
               patients[i].id,
               patients[i].name,
               patients[i].condition,
               patients[i].severity,
               hf[patients[i].hfIndex].name,
               patients[i].isAdmitted ? "Admitted" : "Discharged");
    }
    printf("========================================================================================================\n");
}

// Search patient by name
void searchPatient() {
    if (patientCount == 0) {
        printf("\nNo patients registered yet.\n");
        return;
    }

    char searchName[40];
    printf("\nEnter Patient Name to search: ");
    scanf(" %39[^\n]", searchName);

    int found = 0;
    printf("\nSearch Results:\n");
    printf("========================================================================================================\n");
    printf("%-3s | %-20s | %-30s | %-3s | %-36s | %-10s\n",
           "ID", "Patient Name", "Condition", "Sev", "Health Facility", "Status");
    printf("--------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < patientCount; i++) {
        if (strcasecmp(patients[i].name, searchName) == 0) {
            found = 1;
            printf("%-3d | %-16s | %-28s | %-3d | %-36s | %-10s\n",
                   patients[i].id,
                   patients[i].name,
                   patients[i].condition,
                   patients[i].severity,
                   hf[patients[i].hfIndex].name,
                   patients[i].isAdmitted ? "Admitted" : "Discharged");
        }
    }

    if (!found) {
        printf("No patient found with the name '%s'.\n", searchName);
    }
    printf("========================================================================================================\n");
}

// Discharge patient & free resources
void dischargePatient() {
    showPatients();
    if (patientCount == 0) return;

    int id;
    printf("\nEnter Patient ID to discharge: ");
    scanf("%d", &id);

    if (id < 1 || id > patientCount) {
        printf("Invalid Patient ID.\n");
        return;
    }

    int idx = id - 1;
    if (patients[idx].isAdmitted == 0) {
        printf("Patient %s is already discharged.\n", patients[idx].name);
        return;
    }

    int hIdx = patients[idx].hfIndex;

    if (patients[idx].bedType == 1)      hf[hIdx].icuBeds++;
    else if (patients[idx].bedType == 2) hf[hIdx].generalBeds++;
    else                                 hf[hIdx].observationBeds++;

    if (patients[idx].usedOxygen == 1)     hf[hIdx].oxygenCylinders++;
    if (patients[idx].usedVentilator == 1) hf[hIdx].ventilators++;

    patients[idx].isAdmitted = 0;

    saveData();      // Save freed beds & discharge status to .dat file
    exportToHTML();  // Sync HTML dashboard

    printf("\nPatient %s discharged. Resources freed at %s.\n",
           patients[idx].name, hf[hIdx].name);
}

// Export live data to HTML dashboard
void exportToHTML() {
    FILE *fp = fopen("dashboard.html", "w");
    if (fp == NULL) {
        printf("Could not update dashboard.html\n");
        return;
    }

    fprintf(fp, "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n");
    fprintf(fp, "  <meta charset=\"UTF-8\">\n");
    fprintf(fp, "  <meta http-equiv=\"refresh\" content=\"2\">\n");
    fprintf(fp, "  <title>Hospital Bed Allocation Dashboard</title>\n");
    fprintf(fp, "  <link rel=\"stylesheet\" href=\"style.css\">\n");
    fprintf(fp, "</head>\n<body>\n");

    fprintf(fp, "  <header>\n");
    fprintf(fp, "    <h1>Hospital Bed Allocation Dashboard</h1>\n");
    fprintf(fp, "    <p>Live status synced from %s (auto-updates every 2s)</p>\n", DATA_FILE);
    fprintf(fp, "  </header>\n");

    // Section 1: Hospital Cards (FIXED: loops up to hfCount instead of MAX_HF)
    fprintf(fp, "  <section class=\"container\">\n");
    fprintf(fp, "    <h2>Connected Hospitals &amp; Health Centres (%d Registered)</h2>\n", hfCount);
    fprintf(fp, "    <div class=\"card-grid\">\n");

    for (int i = 0; i < hfCount; i++) {
        fprintf(fp, "      <div class=\"card\">\n");
        fprintf(fp, "        <span class=\"type-tag\">%s</span>\n", hf[i].type);
        fprintf(fp, "        <h3>%s</h3>\n", hf[i].name);
        fprintf(fp, "        <div class=\"stats\">\n");
        fprintf(fp, "          <div><strong>%d</strong><span>ICU Beds</span></div>\n", hf[i].icuBeds);
        fprintf(fp, "          <div><strong>%d</strong><span>General</span></div>\n", hf[i].generalBeds);
        fprintf(fp, "          <div><strong>%d</strong><span>Observ.</span></div>\n", hf[i].observationBeds);
        fprintf(fp, "        </div>\n");
        fprintf(fp, "        <p class=\"equip\">Oxygen: %d | Ventilators: %d</p>\n",
                hf[i].oxygenCylinders, hf[i].ventilators);
        fprintf(fp, "      </div>\n");
    }
    fprintf(fp, "    </div>\n");

    // Section 2: Patient Table
    fprintf(fp, "    <h2>Patient Allocations (%d Total)</h2>\n", patientCount);
    if (patientCount == 0) {
        fprintf(fp, "    <p class=\"empty\">No patients admitted yet. Use the C terminal to admit a patient.</p>\n");
    } else {
        fprintf(fp, "    <table>\n");
        fprintf(fp, "      <tr><th>ID</th><th>Patient Name</th><th>Condition</th><th>Severity</th><th>Hospital</th><th>Status</th></tr>\n");

        for (int i = 0; i < patientCount; i++) {
            const char *sevClass = "mild";
            if (patients[i].severity >= 8)      sevClass = "critical";
            else if (patients[i].severity >= 6) sevClass = "serious";
            else if (patients[i].severity >= 4) sevClass = "moderate";

            fprintf(fp, "      <tr>\n");
            fprintf(fp, "        <td>#%d</td>\n", patients[i].id);
            fprintf(fp, "        <td>%s</td>\n", patients[i].name);
            fprintf(fp, "        <td>%s</td>\n", patients[i].condition);
            fprintf(fp, "        <td><span class=\"badge %s\">%d / 10</span></td>\n", sevClass, patients[i].severity);
            fprintf(fp, "        <td>%s</td>\n", hf[patients[i].hfIndex].name);
            fprintf(fp, "        <td class=\"%s\">%s</td>\n",
                    patients[i].isAdmitted ? "status-in" : "status-out",
                    patients[i].isAdmitted ? "Admitted" : "Discharged");
            fprintf(fp, "      </tr>\n");
        }
        fprintf(fp, "    </table>\n");
    }

    fprintf(fp, "  </section>\n</body>\n</html>\n");
    fclose(fp);
}

// --- MAIN MENU ---
int main() {
    loadData();       // Load saved data from .dat file (or default 6 hospitals on first run)
    exportToHTML();   // Immediately show loaded data on dashboard.html

    int choice = 0;
    do {
        printf("\n===== HEALTHCARE FACILITIES, CAMP BED ALLOCATION SYSTEM =====\n");
        printf("1. View Connected Health Facilities & Beds\n");
        printf("2. Register New Health Facility\n");
        printf("==================================================================\n");
        printf("3. Admit Patient (Auto-Allocate Bed)\n");
        printf("4. View Patient List\n");
        printf("5. Search Patient by Name\n");
        printf("6. Discharge Patient (Free Bed)\n");
        printf("==================================================================\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Please enter a valid number (1-7).\n");
            continue;
        }

        switch (choice) {
            case 1: showHF();           break;
            case 2: newHF();            break;
            case 3: allocateBed();      break;
            case 4: showPatients();     break;
            case 5: searchPatient();    break;
            case 6: dischargePatient(); break;
            case 7: printf("All data saved in %s. Exiting.\n", DATA_FILE); break;
            default: printf("Invalid option. Choose 1 to 7.\n");
        }
    } while (choice != 7);

    return 0;
}