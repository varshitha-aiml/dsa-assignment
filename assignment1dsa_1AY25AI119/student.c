#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int roll_no;
    char name[20];
    float marks;
};

int main()
{
    struct Student *ptr, *temp;
    int n, i, topper = 0;
    float sum = 0, average;
    char choice;

    printf("Enter number of students: ");
    scanf("%d", &n);

    ptr = (struct Student *)malloc(n * sizeof(struct Student));

    if (ptr == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    // Reading student records
    for (i = 0; i < n; i++)
    {
        printf("Enter roll, name, marks: ");
        scanf("%d %19s %f",
              &(ptr + i)->roll_no,
              (ptr + i)->name,
              &(ptr + i)->marks);
    }

    // Calculating average and finding topper
    for (i = 0; i < n; i++)
    {
        sum += (ptr + i)->marks;

        if ((ptr + i)->marks > (ptr + topper)->marks)
        {
            topper = i;
        }
    }

    average = sum / n;

    printf("\nAverage marks: %.2f", average);

    printf("\nTopper: %s (Roll %d, Marks %.2f)",
           (ptr + topper)->name,
           (ptr + topper)->roll_no,
           (ptr + topper)->marks);

    // Asking whether to add two more students
    printf("\n\nAdd 2 more students? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y')
    {
        temp = (struct Student *)realloc(
            ptr, (n + 2) * sizeof(struct Student));

        if (temp == NULL)
        {
            printf("Memory reallocation failed");
            free(ptr);
            return 1;
        }

        ptr = temp;

        // Reading two additional records
        for (i = n; i < n + 2; i++)
        {
            printf("Enter roll, name, marks: ");
            scanf("%d %19s %f",
                  &(ptr + i)->roll_no,
                  (ptr + i)->name,
                  &(ptr + i)->marks);
        }

        n = n + 2;
        sum = 0;
        topper = 0;

        // Recalculating average and topper
        for (i = 0; i < n; i++)
        {
            sum += (ptr + i)->marks;

            if ((ptr + i)->marks > (ptr + topper)->marks)
            {
                topper = i;
            }
        }

        average = sum / n;

        printf("\nUpdated average marks: %.2f", average);

        printf("\nUpdated topper: %s (Roll %d, Marks %.2f)",
               (ptr + topper)->name,
               (ptr + topper)->roll_no,
               (ptr + topper)->marks);
    }

    free(ptr);

    return 0;
}
