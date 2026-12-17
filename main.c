#include <stdio.h>
#include <ctype.h>  // For toupper() to convert lowercase to uppercase

#define MAX_STUDENTS 50
#define MAX_DAYS 10

// Data structure as specified
struct StudentAttendance {
    int rollNo;
    char name[50];
    char days[MAX_DAYS];   // Stores 'P', 'A', or 'L' (or '-' if not recorded yet)
    float presentCount;    // float so it can hold 0.5 if Leave is counted as 0.5
    int totalSessions;
    float attendancePct;
};

// Rule: Treat 'P' as 1.0, 'L' as 0.5, and 'A' as 0.0
void calculateAttendance(struct StudentAttendance *s) {
    s->presentCount = 0.0;
    s->totalSessions = 0;

    for (int i = 0; i < MAX_DAYS; i++) {
        if (s->days[i] == 'P') {
            s->presentCount += 1.0;
            s->totalSessions++;
        } else if (s->days[i] == 'L') {
            s->presentCount += 0.5; // Change to 0.0 if you want Leave to count as 0
            s->totalSessions++;
        } else if (s->days[i] == 'A') {
            s->totalSessions++;
        }
    }

    if (s->totalSessions > 0) {
        s->attendancePct = (s->presentCount / s->totalSessions) * 100.0;
    } else {
        s->attendancePct = 0.0;
    }
}

// Helper function to get a valid status ('P', 'A', or 'L')
char getValidStatus(void) {
    char ch;
    while (1) {
        scanf(" %c", &ch);       // Space before %c ignores leftover newline characters
        ch = (char)toupper((unsigned char)ch); // Normalize lowercase ('p'/'a'/'l') to uppercase

        if (ch == 'P' || ch == 'A' || ch == 'L') {
            return ch;
        } else {
            printf("Invalid input! Please enter P, A, or L: ");
        }
    }
}

int main(void) {
    struct StudentAttendance students[MAX_STUDENTS];
    int n, choice;

    printf("=== Weekly Attendance & Shortage Warning System ===\n");
    printf("Note: 'P' = 1.0 session, 'L' = 0.5 session, 'A' = 0.0 session\n\n");

    printf("Enter number of students (max %d): ", MAX_STUDENTS);
    scanf("%d", &n);

    if (n < 1 || n > MAX_STUDENTS) {
        printf("Invalid number of students! Please enter a value between 1 and %d.\n", MAX_STUDENTS);
        return 1;
    }

    // 1. Add student details and initialize days with '-'
    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Student %d:\n", i + 1);
        printf("Roll No: ");
        scanf("%d", &students[i].rollNo);
        printf("Name: ");
        scanf(" %49[^\n]", students[i].name); // Allows spaces in student names

        for (int d = 0; d < MAX_DAYS; d++) {
            students[i].days[d] = '-'; // '-' means not marked yet
        }
        students[i].presentCount = 0;
        students[i].totalSessions = 0;
        students[i].attendancePct = 0.0;
    }

    // 2. Main Menu Loop
    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Record attendance for a session (all students)\n");
        printf("2. Update an individual student's record for a day\n");
        printf("3. View all students' attendance & shortage warnings\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int day;
            printf("Enter session/day number (1-10): ");
            scanf("%d", &day);

            if (day < 1 || day > MAX_DAYS) {
                printf("Invalid day! Please choose between 1 and 10.\n");
                continue;
            }

            printf("Enter status (P/A/L) for each student for Day %d:\n", day);
            for (int i = 0; i < n; i++) {
                printf("%d - %s: ", students[i].rollNo, students[i].name);
                students[i].days[day - 1] = getValidStatus();
                calculateAttendance(&students[i]);
            }
            printf("Attendance recorded for Day %d!\n", day);

        } else if (choice == 2) {
            int roll, day, found = 0;
            printf("Enter student Roll No: ");
            scanf("%d", &roll);

            for (int i = 0; i < n; i++) {
                if (students[i].rollNo == roll) {
                    found = 1;
                    printf("Enter session/day number to update (1-10): ");
                    scanf("%d", &day);

                    if (day < 1 || day > MAX_DAYS) {
                        printf("Invalid day! Please choose between 1 and 10.\n");
                        break;
                    }

                    printf("Enter new status (P/A/L) for %s on Day %d: ", students[i].name, day);
                    students[i].days[day - 1] = getValidStatus();
                    calculateAttendance(&students[i]);
                    printf("Record updated successfully!\n");
                    break;
                }
            }
            if (!found) {
                printf("Student with Roll No %d not found.\n", roll);
            }

        } else if (choice == 3) {
            printf("\n--- Attendance Report ---\n");
            printf("Roll\tName\t\tPresent\tTotal\tPercentage\n");
            for (int i = 0; i < n; i++) {
                calculateAttendance(&students[i]);
                printf("%d\t%-15s\t%.1f\t%d\t%.2f%%\n",
                       students[i].rollNo,
                       students[i].name,
                       students[i].presentCount,
                       students[i].totalSessions,
                       students[i].attendancePct);
            }

            printf("\n--- Shortage Warnings (Below 75%%) ---\n");
            int shortageFound = 0;
            for (int i = 0; i < n; i++) {
                if (students[i].totalSessions > 0 && students[i].attendancePct < 75.0) {
                    shortageFound = 1;

                    // Count how many consecutive future 'P' sessions are needed to reach 75%
                    float tempPresent = students[i].presentCount;
                    int tempTotal = students[i].totalSessions;
                    int needed = 0;

                    while ((tempPresent / tempTotal) * 100.0 < 75.0) {
                        tempPresent += 1.0;
                        tempTotal += 1;
                        needed++;
                    }

                    printf("Roll %d (%s) -> %.2f%% | Needs %d consecutive future session(s) to reach 75%%\n",
                           students[i].rollNo, students[i].name, students[i].attendancePct, needed);
                }
            }
            if (!shortageFound) {
                printf("No students are below 75%% attendance!\n");
            }

        } else if (choice == 4) {
            printf("Exiting program. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
