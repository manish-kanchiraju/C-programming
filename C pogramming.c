#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "patients.dat"
#define MAX_PATIENTS 100

// Patient structure
struct Patient
{
    int id;
    char name[50];
    int age;
    char gender[10];
    char phone[15];
    char emergency[15];

    char symptoms[100];
    char diagnosis[100];
    char doctor[50];

    char admissionDate[15];
    char dischargeDate[15];

    int inpatient;       // 1 = Inpatient, 0 = Outpatient
    char ward[20];

    float roomCharge;
    float treatmentFee;
    float prescriptionCost;
};

struct Patient patients[MAX_PATIENTS];
int patientCount = 0;
int nextID = 1001;


// --------------------------------------------------
// SAVE DATA - PERSISTENCE
// --------------------------------------------------
void saveData()
{
    FILE *fp;

    fp = fopen(FILE_NAME, "wb");

    if (fp == NULL)
    {
        printf("\nError opening file for saving!\n");
        return;
    }

    fwrite(&patientCount, sizeof(int), 1, fp);
    fwrite(&nextID, sizeof(int), 1, fp);
    fwrite(patients, sizeof(struct Patient), patientCount, fp);

    fclose(fp);

    printf("\nData saved successfully.\n");
}


// --------------------------------------------------
// LOAD DATA - RECOVERY
// --------------------------------------------------
void loadData()
{
    FILE *fp;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("\nNo previous data found.");
        printf("\nStarting with a new patient database.\n");
        return;
    }

    fread(&patientCount, sizeof(int), 1, fp);
    fread(&nextID, sizeof(int), 1, fp);

    if (patientCount < 0 || patientCount > MAX_PATIENTS)
    {
        printf("\nFile integrity error!");
        patientCount = 0;
        nextID = 1001;
        fclose(fp);
        return;
    }

    fread(patients, sizeof(struct Patient), patientCount, fp);

    fclose(fp);

    printf("\nPrevious patient data recovered successfully.\n");
}


// --------------------------------------------------
// REGISTER PATIENT
// --------------------------------------------------
void registerPatient()
{
    struct Patient *p;

    if (patientCount >= MAX_PATIENTS)
    {
        printf("\nPatient storage is full!\n");
        return;
    }

    p = &patients[patientCount];

    p->id = nextID++;

    printf("\n===== PATIENT REGISTRATION =====\n");

    printf("Enter patient name: ");
    scanf(" %[^\n]", p->name);

    printf("Enter age: ");
    scanf("%d", &p->age);

    if (p->age <= 0)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter gender: ");
    scanf("%s", p->gender);

    printf("Enter phone number: ");
    scanf("%s", p->phone);

    printf("Enter emergency contact: ");
    scanf("%s", p->emergency);

    printf("Enter ward (ICU/Emergency/General): ");
    scanf("%s", p->ward);

    p->symptoms[0] = '\0';
    p->diagnosis[0] = '\0';
    p->doctor[0] = '\0';

    p->admissionDate[0] = '\0';
    p->dischargeDate[0] = '\0';

    p->inpatient = 0;

    p->roomCharge = 0;
    p->treatmentFee = 0;
    p->prescriptionCost = 0;

    patientCount++;

    saveData();

    printf("\nPatient registered successfully!");
    printf("\nPatient ID: %d\n", p->id);
}


// --------------------------------------------------
// DIAGNOSIS & MEDICAL RECORD
// --------------------------------------------------
void addMedicalRecord()
{
    int id;
    int found = 0;

    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i].id == id)
        {
            found = 1;

            printf("\nPatient: %s\n", patients[i].name);

            printf("Enter symptoms: ");
            scanf(" %[^\n]", patients[i].symptoms);

            printf("Enter diagnosis: ");
            scanf(" %[^\n]", patients[i].diagnosis);

            printf("Enter attending doctor: ");
            scanf(" %[^\n]", patients[i].doctor);

            printf("Enter admission date: ");
            scanf("%s", patients[i].admissionDate);

            printf("Enter discharge date: ");
            scanf("%s", patients[i].dischargeDate);

            printf("Enter status (1-Inpatient / 0-Outpatient): ");
            scanf("%d", &patients[i].inpatient);

            saveData();

            printf("\nMedical record updated successfully.\n");
            break;
        }
    }

    if (!found)
    {
        printf("\nPatient not found!\n");
    }
}


// --------------------------------------------------
// SEARCH PATIENT
// --------------------------------------------------
void searchPatient()
{
    int id;
    int found = 0;

    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i].id == id)
        {
            found = 1;

            printf("\n===== PATIENT DETAILS =====\n");
            printf("ID           : %d\n", patients[i].id);
            printf("Name         : %s\n", patients[i].name);
            printf("Age          : %d\n", patients[i].age);
            printf("Gender       : %s\n", patients[i].gender);
            printf("Phone        : %s\n", patients[i].phone);
            printf("Ward         : %s\n", patients[i].ward);
            printf("Symptoms     : %s\n", patients[i].symptoms);
            printf("Diagnosis    : %s\n", patients[i].diagnosis);
            printf("Doctor       : %s\n", patients[i].doctor);

            if (patients[i].inpatient)
                printf("Status       : Inpatient\n");
            else
                printf("Status       : Outpatient\n");

            break;
        }
    }

    if (!found)
    {
        printf("\nPatient not found!\n");
    }
}


// --------------------------------------------------
// SORT BY AGE - BUBBLE SORT
// --------------------------------------------------
void sortByAge()
{
    struct Patient temp;

    for (int i = 0; i < patientCount - 1; i++)
    {
        for (int j = 0; j < patientCount - i - 1; j++)
        {
            if (patients[j].age > patients[j + 1].age)
            {
                temp = patients[j];
                patients[j] = patients[j + 1];
                patients[j + 1] = temp;
            }
        }
    }

    printf("\nPatients sorted by age.\n");

    for (int i = 0; i < patientCount; i++)
    {
        printf("ID: %d | Name: %s | Age: %d\n",
               patients[i].id,
               patients[i].name,
               patients[i].age);
    }
}


// --------------------------------------------------
// WARD FILTER
// --------------------------------------------------
void wardFilter()
{
    char ward[20];

    printf("\nEnter ward to filter: ");
    scanf("%s", ward);

    printf("\n===== %s WARD PATIENTS =====\n", ward);

    for (int i = 0; i < patientCount; i++)
    {
        if (strcmp(patients[i].ward, ward) == 0)
        {
            printf("ID: %d | Name: %s | Age: %d\n",
                   patients[i].id,
                   patients[i].name,
                   patients[i].age);
        }
    }
}


// --------------------------------------------------
// BILLING CALCULATOR
// --------------------------------------------------
void calculateBill()
{
    int id;
    int found = 0;

    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i].id == id)
        {
            found = 1;

            printf("\n===== BILLING =====\n");

            printf("Patient Name: %s\n", patients[i].name);

            printf("Enter room charges: ");
            scanf("%f", &patients[i].roomCharge);

            printf("Enter treatment fee: ");
            scanf("%f", &patients[i].treatmentFee);

            printf("Enter prescription cost: ");
            scanf("%f", &patients[i].prescriptionCost);

            float total =
                patients[i].roomCharge +
                patients[i].treatmentFee +
                patients[i].prescriptionCost;

            printf("\n------ ITEMIZED BILL ------\n");

            printf("Room Charge       : %.2f\n",
                   patients[i].roomCharge);

            printf("Treatment Fee     : %.2f\n",
                   patients[i].treatmentFee);

            printf("Prescription Cost : %.2f\n",
                   patients[i].prescriptionCost);

            printf("---------------------------\n");

            printf("TOTAL BILL        : %.2f\n", total);

            saveData();

            break;
        }
    }

    if (!found)
    {
        printf("\nPatient not found!\n");
    }
}


// --------------------------------------------------
// DISPLAY ALL PATIENTS
// --------------------------------------------------
void displayPatients()
{
    if (patientCount == 0)
    {
        printf("\nNo patient records available.\n");
        return;
    }

    printf("\n===== ALL PATIENTS =====\n");

    for (int i = 0; i < patientCount; i++)
    {
        printf("\nID     : %d", patients[i].id);
        printf("\nName   : %s", patients[i].name);
        printf("\nAge    : %d", patients[i].age);
        printf("\nWard   : %s", patients[i].ward);
        printf("\nStatus : %s\n",
               patients[i].inpatient ? "Inpatient" : "Outpatient");
    }
}


// --------------------------------------------------
// MAIN MENU
// --------------------------------------------------
int main()
{
    int choice;

    // Recover previous data
    loadData();

    while (1)
    {
        printf("\n\n====================================");
        printf("\n   HOSPITAL PATIENT TRACKER");
        printf("\n====================================");

        printf("\n1. Register Patient");
        printf("\n2. Add Diagnosis & Medical Record");
        printf("\n3. Search Patient");
        printf("\n4. Sort Patients by Age");
        printf("\n5. Ward Filtering");
        printf("\n6. Calculate Billing");
        printf("\n7. Display All Patients");
        printf("\n8. Save Data");
        printf("\n9. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                registerPatient();
                break;

            case 2:
                addMedicalRecord();
                break;

            case 3:
                searchPatient();
                break;

            case 4:
                sortByAge();
                break;

            case 5:
                wardFilter();
                break;

            case 6:
                calculateBill();
                break;

            case 7:
                displayPatients();
                break;

            case 8:
                saveData();
                break;

            case 9:
                saveData();
                printf("\nThank you!\n");
                return 0;

            default:
                printf("\nInvalid choice!\n");
        }
    }

    return 0;
}