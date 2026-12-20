
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>

struct Student
{
    int id;
    char name[50];
    char department[30];
    int age;
    char phone[20];
    char password[50];

    float marks[5];
    float total;
    float average;
    float cgpa;

    char grade;
};

struct Student students[100];

int studentCount = 0;
char adminPassword[50] = "1234";

jmp_buf adminMenuJump;
jmp_buf studentMenuJump;
jmp_buf *currentRoleMenuJump = NULL;

void clearScreen();
void waitForEnter();
int readInput(const char format[], void *value);
void adminMenu();
void studentMenu();

void addStudent();
void viewAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

void updateMarks();
void calculateResult();
void viewGrade();
void viewCGPA();

void classStatistics();
void findTopper();
void findFailedStudents();
void sortStudents();
void viewDepartment();
void countStudents();

void viewMyProfile(int id);
void viewMyMarks(int id);
void viewMyResult(int id);
void viewMyGrade(int id);
void viewMyCGPA(int id);
void updateMyPhone(int id);
void changeMyPassword(int id);
void changeAdminPassword();

void saveStudents();
void loadStudents();
int saveAdminPassword();
void loadAdminPassword();

int findStudent(int id);

int main()
{
    loadStudents();
    loadAdminPassword();

    int choice;

    while (1)
    {
        clearScreen();

        printf("\n==================================");
        printf("\n     STUDENT MANAGEMENT SYSTEM");
        printf("\n==================================");

        printf("\n1. Admin Login");
        printf("\n2. Student Login");
        printf("\n3. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            clearScreen();
            char username[30];
            char password[50];

            printf("\nEnter Admin Username: ");
            scanf("%29s", username);

            printf("Enter Admin Password: ");
            readInput("%49s", password);
            printf("\n");

            if (strcmp(username, "admin") == 0 &&
                strcmp(password, adminPassword) == 0)
            {
                adminMenu();
            }
            else
            {
                printf("\nWrong username or password!");
                waitForEnter();
            }
        }
        else if (choice == 2)
        {
            int id;

            printf("\nEnter your Student ID: ");
            readInput("%d", &id);

            int index = findStudent(id);
            if (index != -1)
            {
                char password[50];

                printf("Enter your Password: ");
                readInput("%49s", password);

                if (strcmp(students[index].password, password) == 0)
                {
                    studentMenu(id);
                }
                else
                {
                    printf("\nWrong password!");
                    waitForEnter();
                }
            }
            else
            {
                printf("\nStudent not found!");
                waitForEnter();
            }
        }
        else if (choice == 3)
        {
            saveStudents();

            printf("\nProgram closed successfully.\n");
            break;
        }
        else
        {
            printf("\nInvalid choice!");
            waitForEnter();
        }
    }

    return 0;
}

void clearScreen()
{
    system("cls");
}

void waitForEnter()
{
    int character;

    while ((character = getchar()) != '\n' && character != EOF)
    {
    }

    printf("\nPress Enter to continue...");
    getchar();
}

int readInput(const char format[], void *value)
{
    char input[256];

    if (scanf(" %255[^\n]", input) != 1)
    {
        return 0;
    }

    if (strcmp(input, "00") == 0 && currentRoleMenuJump != NULL)
    {
        longjmp(*currentRoleMenuJump, 1);
    }

    return sscanf(input, format, value);
}

int findStudent(int id)
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

void adminMenu()
{
    int choice;

    currentRoleMenuJump = &adminMenuJump;

    while (1)
    {
        setjmp(adminMenuJump);
        clearScreen();

        printf("\n==================================");
        printf("\n             ADMIN MENU");
        printf("\n==================================");

        printf("\n1. Add New Student");
        printf("\n2. View All Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student Information");
        printf("\n5. Delete Student");
        printf("\n6. Update Student Marks");
        printf("\n7. Calculate Student Result");
        printf("\n8. View Student Grade");
        printf("\n9. View Student CGPA");
        printf("\n10. Class Statistics");
        printf("\n11. Find Topper Student");
        printf("\n12. View Failed Students");
        printf("\n13. Sort Students by Marks");
        printf("\n14. View Students by Department");
        printf("\n15. Count Total Students");
        printf("\n16. Change My Password");
        printf("\n17. Logout");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        clearScreen();

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewAllStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                updateMarks();
                break;

            case 7:
                calculateResult();
                break;

            case 8:
                viewGrade();
                break;

            case 9:
                viewCGPA();
                break;

            case 10:
                classStatistics();
                break;

            case 11:
                findTopper();
                break;

            case 12:
                findFailedStudents();
                break;

            case 13:
                sortStudents();
                break;

            case 14:
                viewDepartment();
                break;

            case 15:
                countStudents();
                break;

            case 16:
                changeAdminPassword();
                break;

            case 17:
                saveStudents();
                currentRoleMenuJump = NULL;
                return;

            default:
                printf("\nInvalid choice!");
        }

        waitForEnter();
    }
}

void studentMenu(int id)
{
    int choice;

    currentRoleMenuJump = &studentMenuJump;

    while (1)
    {
        setjmp(studentMenuJump);
        clearScreen();

        printf("\n==================================");
        printf("\n            STUDENT MENU");
        printf("\n==================================");

        printf("\n1. View My Profile");
        printf("\n2. View My Marks");
        printf("\n3. View My Result");
        printf("\n4. View My Grade");
        printf("\n5. View My CGPA");
        printf("\n6. Update My Phone Number");
        printf("\n7. Change My Password");
        printf("\n8. Logout");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        clearScreen();

        switch (choice)
        {
            case 1:
                viewMyProfile(id);
                break;

            case 2:
                viewMyMarks(id);
                break;

            case 3:
                viewMyResult(id);
                break;

            case 4:
                viewMyGrade(id);
                break;

            case 5:
                viewMyCGPA(id);
                break;

            case 6:
                updateMyPhone(id);
                break;

            case 7:
                changeMyPassword(id);
                break;

            case 8:
                saveStudents();
                currentRoleMenuJump = NULL;
                return;

            default:
                printf("\nInvalid choice!");
        }

        waitForEnter();
    }
}

void addStudent()
{
    if (studentCount >= 100)
    {
        printf("\nStudent limit reached!");
        return;
    }

    struct Student *s;

    s = &students[studentCount];

    printf("\nEnter Student ID: ");
    readInput("%d", &s->id);

    if (findStudent(s->id) != -1)
    {
        printf("\nThis ID already exists!");
        return;
    }

    printf("Enter Student Name: ");
    readInput(" %49[^\n]", s->name);

    printf("Enter Department: ");
    readInput(" %29[^\n]", s->department);

    printf("Enter Age: ");
    readInput("%d", &s->age);

    printf("Enter Phone Number: ");
    readInput("%19s", s->phone);

    printf("Enter Student Password: ");
    readInput("%49s", s->password);

    for (int i = 0; i < 5; i++)
    {
        s->marks[i] = 0;
    }

    s->total = 0;
    s->average = 0;
    s->cgpa = 0;
    s->grade = 'N';

    studentCount++;

    saveStudents();

    printf("\nStudent added successfully!");
}

void viewAllStudents()
{
    if (studentCount == 0)
    {
        printf("\nNo student records found!");
        return;
    }

    char studentNames[100][50];

    printf("\n========== ALL STUDENTS ==========\n");

    for (int i = 0; i < studentCount; i++)
    {
        strcpy(studentNames[i], students[i].name);

        printf("\nStudent ID: %d", students[i].id);
        printf("\nName: %s", studentNames[i]);
        printf("\nDepartment: %s", students[i].department);
        printf("\nAge: %d", students[i].age);
        printf("\nPhone: %s", students[i].phone);
        printf("\n----------------------------------");
    }
}

void searchStudent()
{
    int id;

    printf("\nEnter Student ID: ");
    readInput("%d", &id);

    int index = findStudent(id);

    if (index == -1)
    {
        printf("\nStudent not found!");
        return;
    }

    struct Student *s = &students[index];

    printf("\nStudent Found!");
    printf("\nID: %d", s->id);
    printf("\nName: %s", s->name);
    printf("\nDepartment: %s", s->department);
    printf("\nAge: %d", s->age);
    printf("\nPhone: %s", s->phone);
    printf("\nAverage: %.2f", s->average);
    printf("\nGrade: %c", s->grade);
}

void updateStudent()
{
    int id;
    int choice;
    int newID;
    int index;

    printf("\nEnter Student ID: ");
    readInput("%d", &id);

    index = findStudent(id);

    if (index == -1)
    {
        printf("\nStudent not found!");
        return;
    }

    struct Student *s = &students[index];

    printf("\nWhat do you want to update?");
    printf("\n1. ID");
    printf("\n2. Name");
    printf("\n3. Department");
    printf("\n4. Age");
    printf("\n5. Phone Number");
    printf("\n6. Password");
    printf("\nEnter your choice: ");
    readInput("%d", &choice);

    if (choice == 1)
    {
        printf("\nEnter New ID: ");
        readInput("%d", &newID);

        if (findStudent(newID) != -1)
        {
            printf("\nThis ID already exists!");
            return;
        }

        s->id = newID;
    }
    else if (choice == 2)
    {
        printf("\nEnter New Name: ");
        readInput(" %49[^\n]", s->name);
    }
    else if (choice == 3)
    {
        printf("\nEnter New Department: ");
        readInput(" %29[^\n]", s->department);
    }
    else if (choice == 4)
    {
        printf("\nEnter New Age: ");
        readInput("%d", &s->age);
    }
    else if (choice == 5)
    {
        printf("\nEnter New Phone Number: ");
        readInput("%19s", s->phone);
    }
    else if (choice == 6)
    {
        printf("\nEnter New Password: ");
        readInput("%49s", s->password);
    }
    else
    {
        printf("\nInvalid choice!");
        return;
    }

    saveStudents();

    printf("\nStudent information updated!");
}

void deleteStudent()
{
    int id;

    printf("\nEnter Student ID: ");
    readInput("%d", &id);

    int index = findStudent(id);

    if (index == -1)
    {
        printf("\nStudent not found!");
        return;
    }

    for (int i = index; i < studentCount - 1; i++)
    {
        students[i] = students[i + 1];
    }

    studentCount--;

    saveStudents();

    printf("\nStudent deleted successfully!");
}

void updateMarks()
{
    int id;

    printf("\nEnter Student ID: ");
    readInput("%d", &id);

    int index = findStudent(id);

    if (index == -1)
    {
        printf("\nStudent not found!");
        return;
    }

    printf("\nEnter marks for five subjects:\n");

    for (int i = 0; i < 5; i++)
    {
        printf("Subject %d: ", i + 1);
        readInput("%f", &students[index].marks[i]);

        if (students[index].marks[i] < 0 ||
            students[index].marks[i] > 100)
        {
            printf("\nInvalid marks!");
            return;
        }
    }

    calculateResult();

    saveStudents();

    printf("\nMarks updated successfully!");
}

void calculateResult()
{
    for (int i = 0; i < studentCount; i++)
    {
        students[i].total = 0;

        for (int j = 0; j < 5; j++)
        {
            students[i].total += students[i].marks[j];
        }

        students[i].average = students[i].total / 5;

        if (students[i].average >= 80)
        {
            students[i].grade = 'A';
            students[i].cgpa = 4.00;
        }
        else if (students[i].average >= 75)
        {
            students[i].grade = 'B';
            students[i].cgpa = 3.75;
        }
        else if (students[i].average >= 70)
        {
            students[i].grade = 'C';
            students[i].cgpa = 3.50;
        }
        else if (students[i].average >= 65)
        {
            students[i].grade = 'D';
            students[i].cgpa = 3.25;
        }
        else if (students[i].average >= 60)
        {
            students[i].grade = 'E';
            students[i].cgpa = 3.00;
        }
        else if (students[i].average >= 50)
        {
            students[i].grade = 'F';
            students[i].cgpa = 2.50;
        }
        else
        {
            students[i].grade = 'X';
            students[i].cgpa = 0.00;
        }
    }

    saveStudents();

    printf("\nAll student results calculated!");
}

void viewGrade()
{
    int id;

    printf("\nEnter Student ID: ");
    readInput("%d", &id);

    int index = findStudent(id);

    if (index == -1)
    {
        printf("\nStudent not found!");
        return;
    }

    printf("\nStudent Name: %s", students[index].name);
    printf("\nGrade: %c", students[index].grade);
}

void viewCGPA()
{
    int id;

    printf("\nEnter Student ID: ");
    readInput("%d", &id);

    int index = findStudent(id);

    if (index == -1)
    {
        printf("\nStudent not found!");
        return;
    }

    printf("\nStudent Name: %s", students[index].name);
    printf("\nCGPA: %.2f", students[index].cgpa);
}

void classStatistics()
{
    if (studentCount == 0)
    {
        printf("\nNo student records found!");
        return;
    }

    float totalAverage = 0;
    float highest = students[0].average;
    float lowest = students[0].average;

    for (int i = 0; i < studentCount; i++)
    {
        totalAverage += students[i].average;

        if (students[i].average > highest)
        {
            highest = students[i].average;
        }

        if (students[i].average < lowest)
        {
            lowest = students[i].average;
        }
    }

    printf("\n========== CLASS STATISTICS ==========");
    printf("\nTotal Students: %d", studentCount);
    printf("\nClass Average: %.2f", totalAverage / studentCount);
    printf("\nHighest Average: %.2f", highest);
    printf("\nLowest Average: %.2f", lowest);
}

void findTopper()
{
    if (studentCount == 0)
    {
        printf("\nNo student records found!");
        return;
    }

    int index = 0;

    for (int i = 1; i < studentCount; i++)
    {
        if (students[i].average > students[index].average)
        {
            index = i;
        }
    }

    printf("\n========== TOPPER STUDENT ==========");
    printf("\nName: %s", students[index].name);
    printf("\nID: %d", students[index].id);
    printf("\nAverage: %.2f", students[index].average);
    printf("\nGrade: %c", students[index].grade);
}

void findFailedStudents()
{
    int found = 0;

    printf("\n========== FAILED STUDENTS ==========");

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].grade == 'X')
        {
            printf("\nID: %d", students[i].id);
            printf("\nName: %s", students[i].name);
            printf("\nAverage: %.2f", students[i].average);

            found++;
        }
    }

    if (found == 0)
    {
        printf("\nNo failed students found!");
    }
}

void sortStudents()
{
    struct Student temp;

    for (int i = 0; i < studentCount - 1; i++)
    {
        for (int j = 0; j < studentCount - i - 1; j++)
        {
            if (students[j].average < students[j + 1].average)
            {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    saveStudents();

    printf("\nStudents sorted by average marks!");

    viewAllStudents();
}

void viewDepartment()
{
    char department[30];
    int found = 0;

    printf("\nEnter Department Name: ");
    readInput(" %29[^\n]", department);

    for (int i = 0; i < studentCount; i++)
    {
        if (strcmp(students[i].department, department) == 0)
        {
            printf("\nID: %d", students[i].id);
            printf("\nName: %s", students[i].name);
            printf("\nDepartment: %s", students[i].department);
            printf("\n-------------------------");

            found++;
        }
    }

    if (found == 0)
    {
        printf("\nNo students found in this department!");
    }
}

void countStudents()
{
    printf("\nTotal Registered Students: %d", studentCount);
}

void viewMyProfile(int id)
{
    int index = findStudent(id);

    if (index == -1)
    {
        return;
    }

    printf("\n========== MY PROFILE ==========");
    printf("\nStudent ID: %d", students[index].id);
    printf("\nName: %s", students[index].name);
    printf("\nDepartment: %s", students[index].department);
    printf("\nAge: %d", students[index].age);
    printf("\nPhone: %s", students[index].phone);
}

void viewMyMarks(int id)
{
    int index = findStudent(id);

    if (index == -1)
    {
        return;
    }

    printf("\n========== MY MARKS ==========");

    for (int i = 0; i < 5; i++)
    {
        printf("\nSubject %d: %.2f", i + 1, students[index].marks[i]);
    }
}

void viewMyResult(int id)
{
    int index = findStudent(id);

    if (index == -1)
    {
        return;
    }

    printf("\n========== MY RESULT ==========");
    printf("\nTotal Marks: %.2f", students[index].total);
    printf("\nAverage: %.2f", students[index].average);
}

void viewMyGrade(int id)
{
    int index = findStudent(id);

    if (index == -1)
    {
        return;
    }

    printf("\nMy Grade: %c", students[index].grade);
}

void viewMyCGPA(int id)
{
    int index = findStudent(id);

    if (index == -1)
    {
        return;
    }

    printf("\nMy CGPA: %.2f", students[index].cgpa);
}

void updateMyPhone(int id)
{
    int index = findStudent(id);

    if (index == -1)
    {
        return;
    }

    printf("\nEnter New Phone Number: ");
    readInput("%19s", students[index].phone);

    saveStudents();

    printf("\nPhone number updated successfully!");
}

void changeMyPassword(int id)
{
    int index = findStudent(id);

    if (index == -1)
    {
        return;
    }

    char currentPassword[50];
    char newPassword[50];
    char confirmPassword[50];

    printf("\nEnter Current Password: ");
    readInput("%49s", currentPassword);

    if (strcmp(currentPassword, students[index].password) != 0)
    {
        printf("\nCurrent password is incorrect!");
        return;
    }

    printf("Enter New Password: ");
    readInput("%49s", newPassword);

    printf("Confirm New Password: ");
    readInput("%49s", confirmPassword);

    if (strcmp(newPassword, confirmPassword) != 0)
    {
        printf("\nPasswords do not match!");
        return;
    }

    strcpy(students[index].password, newPassword);
    saveStudents();

    printf("\nPassword changed successfully!");
}

void changeAdminPassword()
{
    char currentPassword[50];
    char newPassword[50];
    char confirmPassword[50];

    printf("\nEnter Current Password: ");
    if (!readInput("%49s", currentPassword))
    {
        return;
    }

    if (strcmp(currentPassword, adminPassword) != 0)
    {
        printf("\nCurrent password is incorrect!");
        return;
    }

    printf("Enter New Password: ");
    if (!readInput("%49s", newPassword))
    {
        return;
    }

    printf("Confirm New Password: ");
    if (!readInput("%49s", confirmPassword))
    {
        return;
    }

    if (strcmp(newPassword, confirmPassword) != 0)
    {
        printf("\nPasswords do not match!");
        return;
    }

    char previousPassword[50];
    strcpy(previousPassword, adminPassword);
    strcpy(adminPassword, newPassword);

    if (!saveAdminPassword())
    {
        strcpy(adminPassword, previousPassword);
        printf("\nPassword could not be saved!");
        return;
    }

    printf("\nPassword changed successfully!");
}

int saveAdminPassword()
{
    FILE *file = fopen("admin.txt", "w");

    if (file == NULL)
    {
        printf("\nAdmin password file could not be opened!");
        return 0;
    }

    int saved = fprintf(file, "%s\n", adminPassword) >= 0;
    if (fclose(file) != 0)
    {
        saved = 0;
    }

    return saved;
}

void loadAdminPassword()
{
    FILE *file = fopen("admin.txt", "r");

    if (file == NULL)
    {
        return;
    }

    char savedPassword[50];
    if (fscanf(file, "%49s", savedPassword) == 1)
    {
        strcpy(adminPassword, savedPassword);
    }
    else
    {
        printf("\nAdmin password file could not be read; using default password.");
        waitForEnter();
    }

    fclose(file);
}

void saveStudents()
{
    FILE *file;

    file = fopen("students.txt", "w");

    if (file == NULL)
    {
        printf("\nFile could not be opened!");
        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        fprintf(file, "%d|%s|%s|%d|%s|",
                students[i].id,
                students[i].name,
                students[i].department,
                students[i].age,
                students[i].phone);

        for (int j = 0; j < 5; j++)
        {
            fprintf(file, "%.2f|", students[i].marks[j]);
        }

        fprintf(file, "%s\n", students[i].password);
    }

    fclose(file);
}

void loadStudents()
{
    FILE *file;

    file = fopen("students.txt", "r");

    if (file == NULL)
    {
        return;
    }

    studentCount = 0;

    char line[512];
    while (studentCount < 100 && fgets(line, sizeof(line), file) != NULL)
    {
        if (line[0] == '\n' || line[0] == '\r')
        {
            continue;
        }

        struct Student s;

        int result = sscanf(line,
            "%d|%49[^|]|%29[^|]|%d|%19[^|]|"
            "%f|%f|%f|%f|%f|%49[^\n]",
            &s.id,
            s.name,
            s.department,
            &s.age,
            s.phone,
            &s.marks[0],
            &s.marks[1],
            &s.marks[2],
            &s.marks[3],
            &s.marks[4],
            s.password);

        if (result != 11)
        {
            result = sscanf(line,
                "%d|%49[^|]|%29[^|]|%d|%19[^|]|"
                "%f|%f|%f|%f|%f|",
                &s.id,
                s.name,
                s.department,
                &s.age,
                s.phone,
                &s.marks[0],
                &s.marks[1],
                &s.marks[2],
                &s.marks[3],
                &s.marks[4]);

            if (result != 10)
            {
                break;
            }

            s.password[0] = '\0';
        }

        s.total = 0;

        for (int i = 0; i < 5; i++)
        {
            s.total += s.marks[i];
        }

        s.average = s.total / 5;

        if (s.average >= 80)
        {
            s.grade = 'A';
            s.cgpa = 4.00;
        }
        else if (s.average >= 75)
        {
            s.grade = 'B';
            s.cgpa = 3.75;
        }
        else if (s.average >= 70)
        {
            s.grade = 'C';
            s.cgpa = 3.50;
        }
        else if (s.average >= 65)
        {
            s.grade = 'D';
            s.cgpa = 3.25;
        }
        else if (s.average >= 60)
        {
            s.grade = 'E';
            s.cgpa = 3.00;
        }
        else if (s.average >= 50)
        {
            s.grade = 'F';
            s.cgpa = 2.50;
        }
        else
        {
            s.grade = 'X';
            s.cgpa = 0.00;
        }

        students[studentCount] = s;
        studentCount++;
    }

    fclose(file);
}
