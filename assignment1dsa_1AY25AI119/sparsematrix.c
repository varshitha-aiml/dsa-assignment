#include <stdio.h>

typedef struct
{
    int row, col, value;
} term;

// Function to display triples
void display(term a[])
{
    int i;

    printf("Row\tColumn\tValue\n");

    for(i = 0; i <= a[0].value; i++)
    {
        printf("%d\t%d\t%d\n",
               a[i].row, a[i].col, a[i].value);
    }
}

// Fast transpose function
void fast_transpose(term a[], term b[])
{
    int row_terms[101] = {0};
    int starting_pos[101] = {0};

    int i, j;
    int num_cols = a[0].col;
    int num_terms = a[0].value;

    // Step 1: Initialize header
    b[0].row = a[0].col;
    b[0].col = a[0].row;
    b[0].value = num_terms;

    // Step 2: Count non-zero terms in each column
    for(i = 1; i <= num_terms; i++)
    {
        row_terms[a[i].col]++;
    }

    // Step 3: Calculate starting positions
    starting_pos[0] = 1;

    for(i = 1; i < num_cols; i++)
    {
        starting_pos[i] =
            starting_pos[i - 1] + row_terms[i - 1];
    }

    // Print row_terms array
    printf("\nRow Terms Array:\n");

    for(i = 0; i < num_cols; i++)
        printf("%d ", row_terms[i]);

    // Print starting_pos array
    printf("\n\nStarting Position Array:\n");

    for(i = 0; i < num_cols; i++)
        printf("%d ", starting_pos[i]);

    // Step 4: Place elements in transposed matrix
    for(i = 1; i <= num_terms; i++)
    {
        j = starting_pos[a[i].col]++;

        b[j].row = a[i].col;
        b[j].col = a[i].row;
        b[j].value = a[i].value;
    }
}

int main()
{
    term a[101], b[101];

    int matrix[20][20];
    int rows, cols;
    int i, j, k = 1;

    // Read matrix dimensions
    printf("Enter number of rows and columns: ");
    scanf("%d%d", &rows, &cols);

    // Read matrix elements
    printf("Enter matrix elements:\n");

    for(i = 0; i < rows; i++)
    {
        for(j = 0; j < cols; j++)
        {
            scanf("%d", &matrix[i][j]);

            if(matrix[i][j] != 0)
            {
                a[k].row = i;
                a[k].col = j;
                a[k].value = matrix[i][j];
                k++;
            }
        }
    }

    // Store header information
    a[0].row = rows;
    a[0].col = cols;
    a[0].value = k - 1;

    // Display original triples
    printf("\nOriginal Sparse Matrix Triples:\n");
    display(a);

    // Perform fast transpose
    fast_transpose(a, b);

    // Display transposed triples
    printf("\n\nTransposed Sparse Matrix Triples:\n");
    display(b);

    printf("\nTransposed triples are already in row-major order.\n");

    return 0;
}
