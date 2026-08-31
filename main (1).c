/*
 * ============================================================
 *   Student Result Management System
 *   Author  : [Your Name]
 *   Language: C
 *   Description: Console-based app to manage student records,
 *                calculate grades, and store data to file.
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define NUM_SUBJECTS 5
#define FILE_NAME "students.dat"

/* ── Data Structure ── */
typedef struct {
    int    rollNo;
    char   name[50];
    float  marks[NUM_SUBJECTS];
    float  total;
    float  percentage;
    char   grade;
} Student;

/* ── Subject names ── */
const char *subjects[NUM_SUBJECTS] = {
    "Mathematics",
    "Physics",
    "Chemistry",
    "English",
    "Programming (C)"
};

/* ── Global array & count ── */
Student students[MAX_STUDENTS];
int     studentCount = 0;

/* ══════════════════════════════════════════
   HELPER FUNCTIONS
   ══════════════════════════════════════════ */

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printLine(char ch, int len) {
    for (int i = 0; i < len; i++) printf("%c", ch);
    printf("\n");
}

void pressEnterToContinue() {
    printf("\n  Press ENTER to continue...");
    while (getchar() != '\n');
    getchar();
}

/* Calculate total, percentage, and grade for a student */
void calculateResult(Student *s) {
    s->total = 0;
    for (int i = 0; i < NUM_SUBJECTS; i++)
        s->total += s->marks[i];

    s->percentage = s->total / NUM_SUBJECTS;

    if      (s->percentage >= 90) s->grade = 'O';   /* Outstanding */
    else if (s->percentage >= 75) s->grade = 'A';
    else if (s->percentage >= 60) s->grade = 'B';
    else if (s->percentage >= 50) s->grade = 'C';
    else if (s->percentage >= 40) s->grade = 'D';
    else                           s->grade = 'F';   /* Fail        */
}

const char* gradeDescription(char g) {
    switch (g) {
        case 'O': return "Outstanding";
        case 'A': return "Excellent";
        case 'B': return "Good";
        case 'C': return "Average";
        case 'D': return "Pass";
        default:  return "Fail";
    }
}

/* Check if roll number already exists */
int rollExists(int roll) {
    for (int i = 0; i < studentCount; i++)
        if (students[i].rollNo == roll) return 1;
    return 0;
}

/* Find index of a student by roll number, returns -1 if not found */
int findByRoll(int roll) {
    for (int i = 0; i < studentCount; i++)
        if (students[i].rollNo == roll) return i;
    return -1;
}

/* ══════════════════════════════════════════
   FILE OPERATIONS
   ══════════════════════════════════════════ */

void saveToFile() {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) { printf("  [!] Error saving data.\n"); return; }
    fwrite(&studentCount, sizeof(int), 1, fp);
    fwrite(students, sizeof(Student), studentCount, fp);
    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) return;   /* No file yet — first run */
    fread(&studentCount, sizeof(int), 1, fp);
    fread(students, sizeof(Student), studentCount, fp);
    fclose(fp);
}

/* ══════════════════════════════════════════
   DISPLAY
   ══════════════════════════════════════════ */

void printHeader() {
    printLine('=', 65);
    printf("        STUDENT RESULT MANAGEMENT SYSTEM\n");
    printLine('=', 65);
}

void printTableRow(Student *s) {
    printf("  %-6d %-20s %-8.2f %-10.2f%%  %c (%s)\n",
        s->rollNo, s->name, s->total, s->percentage,
        s->grade, gradeDescription(s->grade));
}

void printTableHeader() {
    printLine('-', 65);
    printf("  %-6s %-20s %-8s %-10s  %s\n",
        "Roll", "Name", "Total", "Percent", "Grade");
    printLine('-', 65);
}

void printStudentDetail(Student *s) {
    printLine('-', 50);
    printf("  Roll No   : %d\n", s->rollNo);
    printf("  Name      : %s\n", s->name);
    printLine('-', 50);
    for (int i = 0; i < NUM_SUBJECTS; i++)
        printf("  %-20s: %.2f\n", subjects[i], s->marks[i]);
    printLine('-', 50);
    printf("  Total     : %.2f / %.0f\n", s->total, (float)(100 * NUM_SUBJECTS));
    printf("  Percentage: %.2f%%\n", s->percentage);
    printf("  Grade     : %c  (%s)\n", s->grade, gradeDescription(s->grade));
    printLine('-', 50);
}

/* ══════════════════════════════════════════
   MENU OPERATIONS
   ══════════════════════════════════════════ */

/* 1. Add Student */
void addStudent() {
    clearScreen();
    printHeader();
    printf("\n  [ ADD NEW STUDENT ]\n\n");

    if (studentCount >= MAX_STUDENTS) {
        printf("  [!] Database full. Cannot add more students.\n");
        pressEnterToContinue();
        return;
    }

    Student s;

    printf("  Enter Roll Number : ");
    scanf("%d", &s.rollNo);

    if (rollExists(s.rollNo)) {
        printf("  [!] Roll number %d already exists!\n", s.rollNo);
        pressEnterToContinue();
        return;
    }

    printf("  Enter Student Name: ");
    scanf(" %[^\n]", s.name);

    printf("\n  Enter marks (out of 100) for each subject:\n\n");
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        float m;
        do {
            printf("    %-20s: ", subjects[i]);
            scanf("%f", &m);
            if (m < 0 || m > 100)
                printf("    [!] Enter a value between 0 and 100.\n");
        } while (m < 0 || m > 100);
        s.marks[i] = m;
    }

    calculateResult(&s);
    students[studentCount++] = s;
    saveToFile();

    printf("\n  [✓] Student added successfully!\n");
    printStudentDetail(&s);
    pressEnterToContinue();
}

/* 2. View All Students */
void viewAllStudents() {
    clearScreen();
    printHeader();
    printf("\n  [ ALL STUDENTS ]\n");

    if (studentCount == 0) {
        printf("\n  No records found.\n");
        pressEnterToContinue();
        return;
    }

    printTableHeader();
    for (int i = 0; i < studentCount; i++)
        printTableRow(&students[i]);
    printLine('-', 65);
    printf("  Total Records: %d\n", studentCount);
    pressEnterToContinue();
}

/* 3. Search Student */
void searchStudent() {
    clearScreen();
    printHeader();
    printf("\n  [ SEARCH STUDENT ]\n\n");

    int roll;
    printf("  Enter Roll Number to search: ");
    scanf("%d", &roll);

    int idx = findByRoll(roll);
    if (idx == -1) {
        printf("\n  [!] Student with Roll No %d not found.\n", roll);
    } else {
        printf("\n  [✓] Record found:\n");
        printStudentDetail(&students[idx]);
    }
    pressEnterToContinue();
}

/* 4. Update Marks */
void updateStudent() {
    clearScreen();
    printHeader();
    printf("\n  [ UPDATE STUDENT MARKS ]\n\n");

    int roll;
    printf("  Enter Roll Number to update: ");
    scanf("%d", &roll);

    int idx = findByRoll(roll);
    if (idx == -1) {
        printf("\n  [!] Student with Roll No %d not found.\n", roll);
        pressEnterToContinue();
        return;
    }

    printf("\n  Current record:\n");
    printStudentDetail(&students[idx]);

    printf("\n  Enter new marks:\n\n");
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        float m;
        do {
            printf("    %-20s [current: %.2f]: ", subjects[i], students[idx].marks[i]);
            scanf("%f", &m);
            if (m < 0 || m > 100)
                printf("    [!] Enter a value between 0 and 100.\n");
        } while (m < 0 || m > 100);
        students[idx].marks[i] = m;
    }

    calculateResult(&students[idx]);
    saveToFile();

    printf("\n  [✓] Record updated!\n");
    printStudentDetail(&students[idx]);
    pressEnterToContinue();
}

/* 5. Delete Student */
void deleteStudent() {
    clearScreen();
    printHeader();
    printf("\n  [ DELETE STUDENT ]\n\n");

    int roll;
    printf("  Enter Roll Number to delete: ");
    scanf("%d", &roll);

    int idx = findByRoll(roll);
    if (idx == -1) {
        printf("\n  [!] Student with Roll No %d not found.\n", roll);
        pressEnterToContinue();
        return;
    }

    printf("\n  Record to delete:\n");
    printStudentDetail(&students[idx]);

    printf("\n  Are you sure? (y/n): ");
    char ch; scanf(" %c", &ch);

    if (tolower(ch) == 'y') {
        for (int i = idx; i < studentCount - 1; i++)
            students[i] = students[i + 1];
        studentCount--;
        saveToFile();
        printf("\n  [✓] Student deleted successfully.\n");
    } else {
        printf("\n  Deletion cancelled.\n");
    }
    pressEnterToContinue();
}

/* 6. Class Summary / Toppers */
void classSummary() {
    clearScreen();
    printHeader();
    printf("\n  [ CLASS SUMMARY ]\n");

    if (studentCount == 0) {
        printf("\n  No records found.\n");
        pressEnterToContinue();
        return;
    }

    float totalPct = 0, highest = 0, lowest = 100;
    int topIdx = 0, botIdx = 0;
    int gradeCount[6] = {0}; /* O,A,B,C,D,F */

    for (int i = 0; i < studentCount; i++) {
        float p = students[i].percentage;
        totalPct += p;
        if (p > highest) { highest = p; topIdx = i; }
        if (p < lowest)  { lowest  = p; botIdx = i; }

        switch (students[i].grade) {
            case 'O': gradeCount[0]++; break;
            case 'A': gradeCount[1]++; break;
            case 'B': gradeCount[2]++; break;
            case 'C': gradeCount[3]++; break;
            case 'D': gradeCount[4]++; break;
            default:  gradeCount[5]++; break;
        }
    }

    printLine('-', 50);
    printf("  Total Students   : %d\n", studentCount);
    printf("  Class Average    : %.2f%%\n", totalPct / studentCount);
    printf("  Highest Score    : %.2f%% (%s)\n", highest, students[topIdx].name);
    printf("  Lowest Score     : %.2f%% (%s)\n", lowest,  students[botIdx].name);
    printLine('-', 50);
    printf("  Grade Distribution:\n\n");
    const char *gLabels[] = {"O (Outstanding)","A (Excellent)","B (Good)","C (Average)","D (Pass)","F (Fail)"};
    for (int i = 0; i < 6; i++)
        printf("    %-20s: %d student(s)\n", gLabels[i], gradeCount[i]);
    printLine('-', 50);

    pressEnterToContinue();
}

/* ══════════════════════════════════════════
   MAIN MENU
   ══════════════════════════════════════════ */

void showMenu() {
    clearScreen();
    printHeader();
    printf("\n");
    printf("    1. Add New Student\n");
    printf("    2. View All Students\n");
    printf("    3. Search Student by Roll No\n");
    printf("    4. Update Student Marks\n");
    printf("    5. Delete Student\n");
    printf("    6. Class Summary & Toppers\n");
    printf("    0. Exit\n");
    printf("\n");
    printLine('-', 65);
    printf("    Enter your choice: ");
}

int main() {
    loadFromFile();

    int choice;
    do {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent();     break;
            case 2: viewAllStudents(); break;
            case 3: searchStudent();  break;
            case 4: updateStudent();  break;
            case 5: deleteStudent();  break;
            case 6: classSummary();   break;
            case 0:
                clearScreen();
                printf("\n  Goodbye! Data saved to '%s'.\n\n", FILE_NAME);
                break;
            default:
                printf("\n  [!] Invalid choice. Try again.\n");
                pressEnterToContinue();
        }
    } while (choice != 0);

    return 0;
}
