#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "members.dat"

typedef struct {
    int id;
    char name[100];
    char batch[20];             
    char membership[10];        
    char regDate[20];           
    char dob[20];               
    char interest[10];          
} Student;

Student *db = NULL;     
int count = 0;          
void loadDatabase() {
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp) return;

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    count = size / sizeof(Student);
    rewind(fp);

    db = (Student*) malloc(size);
    fread(db, sizeof(Student), count, fp);
    fclose(fp);
}

void saveDatabase() {
    FILE *fp = fopen(FILENAME, "wb");
    if (!fp) {
        printf("Error saving file!\n");
        return;
    }
    fwrite(db, sizeof(Student), count, fp);
    fclose(fp);
}
int findStudent(int id) {
    for (int i = 0; i < count; i++)
        if (db[i].id == id)
            return i;
    return -1;
}

int isDuplicate(int id) {
    return findStudent(id) != -1;
}
void addStudent() {
    Student s;

    printf("Enter Student ID: ");
    scanf("%d", &s.id);

    if (isDuplicate(s.id)) {
        printf("Error: Student ID already exists!\n");
        return;
    }

    printf("Enter Full Name: ");
    getchar(); 
    fgets(s.name, 100, stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", s.batch);

    printf("Enter Membership Type (IEEE/ACM): ");
    scanf("%s", s.membership);

    printf("Enter Registration Date (YYYY-MM-DD): ");
    scanf("%s", s.regDate);

    printf("Enter Date of Birth (YYYY-MM-DD): ");
    scanf("%s", s.dob);

    printf("Interest (IEEE/ACM/Both): ");
    scanf("%s", s.interest);

    db = realloc(db, (count + 1) * sizeof(Student));
    db[count++] = s;

    saveDatabase();
    printf("Student added successfully!\n");
}

void updateStudent() {
    int id;
    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    int index = findStudent(id);
    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    printf("Update Batch: ");
    scanf("%s", db[index].batch);

    printf("Update Membership Type: ");
    scanf("%s", db[index].membership);

    saveDatabase();
    printf("Record updated!\n");
}

void deleteStudent() {
    int id;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    int index = findStudent(id);
    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    for (int i = index; i < count - 1; i++)
        db[i] = db[i + 1];

    count--;
    db = realloc(db, count * sizeof(Student));

    saveDatabase();
    printf("Record deleted!\n");
}

void viewAll() {
    if (count == 0) {
        printf("No students registered.\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    for (int i = 0; i < count; i++) {
        printf("\nID: %d\nName: %s\nBatch: %s\nMembership: %s\nReg Date: %s\nDOB: %s\nInterest: %s\n",
            db[i].id, db[i].name, db[i].batch, db[i].membership,
            db[i].regDate, db[i].dob, db[i].interest);
    }
}
void reportBatch() {
    char batch[20];
    char type[10];

    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", batch);

    printf("Enter Membership Filter (IEEE/ACM/Both): ");
    scanf("%s", type);

    printf("\n--- Report: %s students in %s ---\n", type, batch);

    for (int i = 0; i < count; i++) {
        if (strcmp(db[i].batch, batch) == 0 &&
            strcmp(db[i].interest, type) == 0) {

            printf("ID: %d | Name: %s\n", db[i].id, db[i].name);
        }
    }
}
void menu() {
    int ch;

    do {
        printf("\n===== IEEE / ACM Membership System =====\n");
        printf("1. Register New Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Generate Batch-wise Report\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);
  switch (ch) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: viewAll(); break;
            case 5: reportBatch(); break;
            case 6: saveDatabase(); printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (ch != 6);
}
int main() {
    loadDatabase();
    menu();

    free(db);
    return 0;
}
