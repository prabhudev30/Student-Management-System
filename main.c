#include <stdio.h>

#define DATA_FILE "students.txt"

struct Student
{
    int roll;
    char name[50];
    float marks;
};

/* Discard the rest of the current input line. */
void clearInput()
{
    int ch;
    while((ch = getchar()) != '\n' && ch != EOF) { }
}

/* Read an int; re-prompt on invalid input. Returns 0 on EOF. */
int readInt(const char *prompt, int *out)
{
    while(1)
    {
        printf("%s", prompt);
        int rc = scanf("%d", out);
        if(rc == EOF) return 0;
        clearInput();
        if(rc == 1) return 1;
        printf("Please enter a whole number.\n");
    }
}

/* Read a float in [min, max]; re-prompt on invalid input. Returns 0 on EOF. */
int readMarks(const char *prompt, float *out)
{
    while(1)
    {
        printf("%s", prompt);
        int rc = scanf("%f", out);
        if(rc == EOF) return 0;
        clearInput();
        if(rc == 1 && *out >= 0 && *out <= 100) return 1;
        printf("Please enter marks between 0 and 100.\n");
    }
}

void addStudent()
{
    struct Student s;

    if(!readInt("\nEnter Roll Number: ", &s.roll)) return;

    printf("Enter Name (one word): ");
    if(scanf("%49s", s.name) != 1) return;
    clearInput();

    if(!readMarks("Enter Marks: ", &s.marks)) return;

    FILE *fp = fopen(DATA_FILE, "a");
    if(fp == NULL)
    {
        printf("\nError: could not open %s for writing.\n", DATA_FILE);
        return;
    }

    fprintf(fp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    fclose(fp);

    printf("\nStudent Added Successfully!\n");
}

void viewStudents()
{
    struct Student s;
    int count = 0;

    FILE *fp = fopen(DATA_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo records found\n");
        return;
    }

    printf("\nRoll\tName\tMarks\n");

    while(fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3)
    {
        printf("%d\t%s\t%.2f\n", s.roll, s.name, s.marks);
        count++;
    }

    fclose(fp);

    if(count == 0)
        printf("No records found\n");
}

int main()
{
    int choice;

    while(1)
    {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Exit\n");

        if(!readInt("Enter your choice: ", &choice))
        {
            printf("\nExiting...\n");
            return 0;
        }

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
