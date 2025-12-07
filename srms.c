#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CREDENTIAL_FILE "credentials.txt"
#define STUDENT_FILE "students.txt"

struct student {
    int roll;
    char name[50];
    float marks;
};

char currentUser[20];
char currentRole[20];


int loginsystem(void);
void mainmenu(void);
void admin_menu(void);
void user_menu(void);
void add_student(void);
void display_students(void);
void search_student(void);
void update_student(void);
void delete_student(void);

int main(void) {
    if (loginsystem()) {
        mainmenu();
    } else {
        printf("Login failed! Exiting...\n");
    }
    return 0;
}

int loginsystem(void) {
    char username[20], password[20];
    char fileUser[20], filepass[20], filerole[10];

    printf("============== LOGIN SCREEN ============\n");
    printf("Enter username: ");
    scanf("%19s", username);
    printf("Enter password: ");
    scanf("%19s", password);

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("Error opening credentials file.\n");
        return 0;
    }

    while (fscanf(fp, "%19s %19s %9s", fileUser, filepass, filerole) != EOF) {
        if (strcmp(username, fileUser) == 0 && strcmp(password, filepass) == 0) {
            strcpy(currentUser, fileUser);
            strcpy(currentRole, filerole);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void mainmenu(void) {
    if (strcmp(currentRole, "admin") == 0) {
        admin_menu();
    } else {
        user_menu();
    }
}

void admin_menu(void) {
    int choice;

    while (1) {
        printf("\n=== Admin Menu ===\n");
        printf("1. Add new Student\n");
        printf("2. Display all Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            // clear input buffer
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }

        switch (choice) {
            case 1: add_student(); break;
            case 2: display_students(); break;
            case 3: search_student(); break;
            case 4: update_student(); break;
            case 5: delete_student(); break;
            case 6:
                printf("Logging out...\n");
                return;  // back to mainmenu / main
            default:
                printf("Invalid choice!\n");
        }
    }
}

void user_menu(void) {
    int choice;

    while (1) {
        printf("\n=== User Menu ===\n");
        printf("1. Display all Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }

        switch (choice) {
            case 1: display_students(); break;
            case 2: search_student(); break;
            case 3:
                printf("Logging out...\n");
                return;
            default:
                printf("Invalid choice!\n");
        }
    }
}

void add_student(void) {
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error opening student file.\n");
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &st.roll);
    printf("Enter name: ");
    scanf("%49s", st.name);
    printf("Enter marks: ");
    scanf("%f", &st.marks);

    fprintf(fp, "%d %s %.2f\n", st.roll, st.name, st.marks);
    fclose(fp);
    printf("Student added successfully.\n");
}

void display_students(void) {
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("Error opening student file or no records yet.\n");
        return;
    }

    printf("\n=== Student List ===\n");
    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) != EOF) {
        printf("Roll: %d, Name: %s, Marks: %.2f\n", st.roll, st.name, st.marks);
    }
    fclose(fp);
}

void search_student(void) {
    int roll, found = 0;
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("Error opening student file.\n");
        return;
    }

    printf("Enter roll number to search: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) != EOF) {
        if (st.roll == roll) {
            printf("Student found: Roll: %d, Name: %s, Marks: %.2f\n",
                   st.roll, st.name, st.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with roll number %d not found.\n", roll);
    }

    fclose(fp);
}

void update_student(void) {
    int roll, found = 0;
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!fp || !temp) {
        printf("Error opening student file.\n");
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        return;
    }

    printf("Enter roll number to update: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) != EOF) {
        if (st.roll == roll) {
            printf("Enter new name: ");
            scanf("%49s", st.name);
            printf("Enter new marks: ");
            scanf("%f", &st.marks);
            found = 1;
            printf("Student record updated successfully.\n");
        }
        fprintf(temp, "%d %s %.2f\n", st.roll, st.name, st.marks);
    }

    if (!found) {
        printf("Student with roll number %d not found.\n", roll);
    }

    fclose(fp);
    fclose(temp);
    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);
}

void delete_student(void) {
    int roll, found = 0;
    struct student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!fp || !temp) {
        printf("Error opening student file.\n");
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        return;
    }

    printf("Enter roll number to delete: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) != EOF) {
        if (st.roll == roll) {
            found = 1;
            printf("Student with roll number %d deleted successfully.\n", roll);
            continue;  // skip writing this record
        }
        fprintf(temp, "%d %s %.2f\n", st.roll, st.name, st.marks);
    }

    if (!found) {
        printf("Student with roll number %d not found.\n", roll);
    }

    fclose(fp);
    fclose(temp);
    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);
}
