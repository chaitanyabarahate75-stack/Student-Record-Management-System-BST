#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
    struct Student *left, *right;
};

struct Student* createStudent()
{
    struct Student *newNode;
    newNode = (struct Student*)malloc(sizeof(struct Student));

    printf("Enter Roll Number: ");
    scanf("%d", &newNode->roll);

    printf("Enter Student Name: ");
    scanf(" %[^\n]", newNode->name);

    printf("Enter Marks: ");
    scanf("%f", &newNode->marks);

    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

struct Student* insert(struct Student *root)
{
    struct Student *newNode = createStudent();

    if (root == NULL)
        return newNode;

    struct Student *temp = root;

    while (1)
    {
        if (newNode->roll < temp->roll)
        {
            if (temp->left == NULL)
            {
                temp->left = newNode;
                break;
            }
            temp = temp->left;
        }
        else if (newNode->roll > temp->roll)
        {
            if (temp->right == NULL)
            {
                temp->right = newNode;
                break;
            }
            temp = temp->right;
        }
        else
        {
            printf("Roll Number Already Exists!\n");
            free(newNode);
            break;
        }
    }

    return root;
}

void display(struct Student *root)
{
    if (root == NULL)
        return;

    display(root->left);

    printf("\nRoll Number: %d", root->roll);
    printf("\nName: %s", root->name);
    printf("\nMarks: %.2f\n", root->marks);

    display(root->right);
}

void search(struct Student *root, int roll)
{
    while (root != NULL)
    {
        if (roll == root->roll)
        {
            printf("\nStudent Found!");
            printf("\nRoll Number: %d", root->roll);
            printf("\nName: %s", root->name);
            printf("\nMarks: %.2f\n", root->marks);
            return;
        }
        else if (roll < root->roll)
            root = root->left;
        else
            root = root->right;
    }

    printf("\nStudent Not Found!\n");
}

struct Student* findMin(struct Student *root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

struct Student* deleteStudent(struct Student *root, int roll)
{
    if (root == NULL)
        return NULL;

    if (roll < root->roll)
        root->left = deleteStudent(root->left, roll);

    else if (roll > root->roll)
        root->right = deleteStudent(root->right, roll);

    else
    {
        if (root->left == NULL)
        {
            struct Student *temp = root->right;
            free(root);
            return temp;
        }

        else if (root->right == NULL)
        {
            struct Student *temp = root->left;
            free(root);
            return temp;
        }

        struct Student *temp = findMin(root->right);

        root->roll = temp->roll;
        snprintf(root->name, sizeof(root->name), "%s", temp->name);
        root->marks = temp->marks;

        root->right = deleteStudent(root->right, temp->roll);
    }

    return root;
}

int main()
{
    struct Student *root = NULL;
    int choice, roll;

    while (1)
    {
        printf("\n\n===== STUDENT RECORD MANAGEMENT =====");
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Delete Student");
        printf("\n5. Exit");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                root = insert(root);
                printf("\nStudent Added Successfully!");
                break;

            case 2:
                if (root == NULL)
                    printf("\nNo Records Found!");
                else
                    display(root);
                break;

            case 3:
                printf("\nEnter Roll Number to Search: ");
                scanf("%d", &roll);
                search(root, roll);
                break;

            case 4:
                printf("\nEnter Roll Number to Delete: ");
                scanf("%d", &roll);

                if (root == NULL)
                    printf("\nNo Records Found!");
                else
                {
                    root = deleteStudent(root, roll);
                    printf("\nDelete Operation Completed.");
                }
                break;

            case 5:
                printf("\nThank You!");
                return 0;

            default:
                printf("\nInvalid Choice!");
        }
    }
}
