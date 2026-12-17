# Weekly Attendance & Shortage Warning System

**Roll No:** `26011CSEAI0178`

## Overview
A C console application to track daily student attendance across up to 10 sessions for up to 50 students, calculate weighted attendance percentages, and generate shortage warnings for students below the 75% threshold.

### Features
- Stores student records using `struct StudentAttendance` (`rollNo`, `name`, `days[10]`, `presentCount`, `totalSessions`, `attendancePct`).
- Supports recording attendance for a session (Days 1–10) across all students or updating an individual student's record for a specific day.
- Calculates attendance percentage with weighted statuses:
  - `P` (Present) = `1.0` session
  - `L` (Leave) = `0.5` session
  - `A` (Absent) = `0.0` session
- Normalizes lowercase inputs (`p`, `a`, `l`) to uppercase and rejects invalid status characters.
- Lists students below 75% attendance along with the exact number of consecutive future `P` sessions needed to reach 75%.

## How to Compile and Run

### Compile
```bash
gcc -Wall -Wextra main.c -o attendance
```

### Run
```bash
./attendance
```

## Sample Input and Output

### Sample Input
```text
2
101
Aarav Sharma
102
Diya Patel
1
1
p
a
1
2
P
l
3
2
102
1
P
3
4
```

### Sample Output
```text
=== Weekly Attendance & Shortage Warning System ===
Note: 'P' = 1.0 session, 'L' = 0.5 session, 'A' = 0.0 session

Enter number of students (max 50): 2

Enter details for Student 1:
Roll No: 101
Name: Aarav Sharma

Enter details for Student 2:
Roll No: 102
Name: Diya Patel

--- MENU ---
1. Record attendance for a session (all students)
2. Update an individual student's record for a day
3. View all students' attendance & shortage warnings
4. Exit
Enter your choice: 1
Enter session/day number (1-10): 1
Enter status (P/A/L) for each student for Day 1:
101 - Aarav Sharma: p
102 - Diya Patel: a
Attendance recorded for Day 1!

--- MENU ---
1. Record attendance for a session (all students)
2. Update an individual student's record for a day
3. View all students' attendance & shortage warnings
4. Exit
Enter your choice: 1
Enter session/day number (1-10): 2
Enter status (P/A/L) for each student for Day 2:
101 - Aarav Sharma: P
102 - Diya Patel: l
Attendance recorded for Day 2!

--- MENU ---
1. Record attendance for a session (all students)
2. Update an individual student's record for a day
3. View all students' attendance & shortage warnings
4. Exit
Enter your choice: 3

--- Attendance Report ---
Roll	Name		Present	Total	Percentage
101	Aarav Sharma   	2.0	2	100.00%
102	Diya Patel     	0.5	2	25.00%

--- Shortage Warnings (Below 75%) ---
Roll 102 (Diya Patel) -> 25.00% | Needs 4 consecutive future session(s) to reach 75%

--- MENU ---
1. Record attendance for a session (all students)
2. Update an individual student's record for a day
3. View all students' attendance & shortage warnings
4. Exit
Enter your choice: 2
Enter student Roll No: 102
Enter session/day number to update (1-10): 1
Enter new status (P/A/L) for Diya Patel on Day 1: P
Record updated successfully!

--- MENU ---
1. Record attendance for a session (all students)
2. Update an individual student's record for a day
3. View all students' attendance & shortage warnings
4. Exit
Enter your choice: 3

--- Attendance Report ---
Roll	Name		Present	Total	Percentage
101	Aarav Sharma   	2.0	2	100.00%
102	Diya Patel     	1.5	2	75.00%

--- Shortage Warnings (Below 75%) ---
No students are below 75% attendance!

--- MENU ---
1. Record attendance for a session (all students)
2. Update an individual student's record for a day
3. View all students' attendance & shortage warnings
4. Exit
Enter your choice: 4
Exiting program. Goodbye!
```
