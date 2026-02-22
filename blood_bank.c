#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "bloodbank.dat"
#define LOW_STOCK_LIMIT 5

/* ================= STRUCTURE ================= */

struct Donor {
    int id;
    char name[50];
    char bloodGroup[5];
    int units;
};

/* ================= FUNCTION DECLARATIONS ================= */

void addDonor();
void displayDonors();
void searchByID();
void searchByBloodGroup();
void issueBlood();
void deleteDonor();
void updateDonor();
void totalDonors();
void stockSummary();
void lowStockAlert();
int  isValidBloodGroup(char bg[]);
int  isDuplicateID(int id);

/* ================= MAIN FUNCTION ================= */

int main() {
    int choice;

    do {
        printf("\n===== LIFE LINE BLOOD BANK SYSTEM =====\n");
        printf("1. Add Donor\n");
        printf("2. Display All Donors\n");
        printf("3. Search Donor by ID\n");
        printf("4. Search by Blood Group\n");
        printf("5. Issue Blood\n");
        printf("6. Delete Donor\n");
        printf("7. Update Donor\n");
        printf("8. Total Donors\n");
        printf("9. Stock Summary\n");
        printf("10. Low Stock Alert\n");
        printf("11. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addDonor(); break;
            case 2: displayDonors(); break;
            case 3: searchByID(); break;
            case 4: searchByBloodGroup(); break;
            case 5: issueBlood(); break;
            case 6: deleteDonor(); break;
            case 7: updateDonor(); break;
            case 8: totalDonors(); break;
            case 9: stockSummary(); break;
            case 10: lowStockAlert(); break;
            case 11: printf("Exiting Program...\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while(choice != 11);

    return 0;
}

/* ================= FUNCTION DEFINITIONS ================= */

/* 1. Add Donor */
void addDonor() {
    FILE *fp = fopen(FILE_NAME, "ab");
    struct Donor d;

    printf("Enter Donor ID: ");
    scanf("%d", &d.id);

    if(isDuplicateID(d.id)) {
        printf("Duplicate ID not allowed!\n");
        fclose(fp);
        return;
    }

    printf("Enter Name: ");
    scanf("%s", d.name);

    printf("Enter Blood Group: ");
    scanf("%s", d.bloodGroup);

    if(!isValidBloodGroup(d.bloodGroup)) {
        printf("Invalid Blood Group!\n");
        fclose(fp);
        return;
    }

    printf("Enter Units: ");
    scanf("%d", &d.units);

    fwrite(&d, sizeof(d), 1, fp);
    fclose(fp);

    printf("Donor Added Successfully!\n");
}

/* 2. Display Donors */
void displayDonors() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Donor d;

    if(fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\nID\tName\tBlood\tUnits\n");
    printf("----------------------------------\n");

    while(fread(&d, sizeof(d), 1, fp)) {
        printf("%d\t%s\t%s\t%d\n",
               d.id, d.name, d.bloodGroup, d.units);
    }

    fclose(fp);
}

/* 3. Search by ID */
void searchByID() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Donor d;
    int id, found = 0;

    printf("Enter ID to search: ");
    scanf("%d", &id);

    while(fread(&d, sizeof(d), 1, fp)) {
        if(d.id == id) {
            printf("Found: %s | %s | %d units\n",
                   d.name, d.bloodGroup, d.units);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Donor not found!\n");

    fclose(fp);
}

/* 4. Search by Blood Group */
void searchByBloodGroup() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Donor d;
    char bg[5];
    int found = 0;

    printf("Enter Blood Group: ");
    scanf("%s", bg);

    while(fread(&d, sizeof(d), 1, fp)) {
        if(strcmp(d.bloodGroup, bg) == 0) {
            printf("%s | %d units\n", d.name, d.units);
            found = 1;
        }
    }

    if(!found)
        printf("No matching blood group found.\n");

    fclose(fp);
}

/* 5. Issue Blood */
void issueBlood() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    struct Donor d;
    char bg[5];
    int required;

    printf("Enter Blood Group: ");
    scanf("%s", bg);

    printf("Enter Required Units: ");
    scanf("%d", &required);

    while(fread(&d, sizeof(d), 1, fp)) {
        if(strcmp(d.bloodGroup, bg) == 0 && d.units >= required) {

            d.units -= required;

            fseek(fp, -sizeof(d), SEEK_CUR);
            fwrite(&d, sizeof(d), 1, fp);

            printf("Blood Issued Successfully!\n");
            fclose(fp);
            return;
        }
    }

    printf("Insufficient Stock!\n");
    fclose(fp);
}

/* 6. Delete Donor */
void deleteDonor() {
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct Donor d;
    int id, found = 0;

    printf("Enter ID to delete: ");
    scanf("%d", &id);

    while(fread(&d, sizeof(d), 1, fp)) {
        if(d.id != id)
            fwrite(&d, sizeof(d), 1, temp);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if(found)
        printf("Donor deleted successfully.\n");
    else
        printf("Donor not found.\n");
}

/* 7. Update Donor */
void updateDonor() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    struct Donor d;
    int id, found = 0;

    printf("Enter ID to update: ");
    scanf("%d", &id);

    while(fread(&d, sizeof(d), 1, fp)) {
        if(d.id == id) {

            printf("Enter New Name: ");
            scanf("%s", d.name);

            printf("Enter New Blood Group: ");
            scanf("%s", d.bloodGroup);

            if(!isValidBloodGroup(d.bloodGroup)) {
                printf("Invalid Blood Group!\n");
                fclose(fp);
                return;
            }

            printf("Enter New Units: ");
            scanf("%d", &d.units);

            fseek(fp, -sizeof(d), SEEK_CUR);
            fwrite(&d, sizeof(d), 1, fp);

            found = 1;
            break;
        }
    }

    if(found)
        printf("Donor Updated Successfully!\n");
    else
        printf("Donor not found!\n");

    fclose(fp);
}

/* 8. Total Donors */
void totalDonors() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Donor d;
    int count = 0;

    while(fread(&d, sizeof(d), 1, fp))
        count++;

    printf("Total Donors: %d\n", count);

    fclose(fp);
}

/* 9. Stock Summary */
void stockSummary() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Donor d;
    int total = 0;

    while(fread(&d, sizeof(d), 1, fp))
        total += d.units;

    printf("Total Blood Units Available: %d\n", total);

    fclose(fp);
}

/* 10. Low Stock Alert */
void lowStockAlert() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Donor d;
    int total = 0;

    while(fread(&d, sizeof(d), 1, fp))
        total += d.units;

    if(total < LOW_STOCK_LIMIT)
        printf("⚠ Low Stock Alert! Total units below %d\n", LOW_STOCK_LIMIT);
    else
        printf("Stock levels are sufficient.\n");

    fclose(fp);
}

/* 11. Validate Blood Group */
int isValidBloodGroup(char bg[]) {
    char valid[8][5] = {"A+","A-","B+","B-","O+","O-","AB+","AB-"};

    for(int i = 0; i < 8; i++) {
        if(strcmp(bg, valid[i]) == 0)
            return 1;
    }
    return 0;
}

/* Duplicate ID Check */
int isDuplicateID(int id) {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Donor d;

    if(fp == NULL)
        return 0;

    while(fread(&d, sizeof(d), 1, fp)) {
        if(d.id == id) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}
