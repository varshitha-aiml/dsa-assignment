#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    char name[20];
    int emp_id;

    enum { FULL_TIME, CONTRACT } type;

    union
    {
        float salary;

        struct
        {
            float hourly_rate;
            int hours_worked;
        } contract_info;

    } pay;

} Employee;

int main()
{
    Employee *emp;
    int n, i;
    float total_bill = 0, total_pay;

    // Read number of employees
    printf("Enter number of employees: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Invalid number of employees");
        return 0;
    }

    // Dynamic memory allocation
    emp = (Employee *)malloc(n * sizeof(Employee));

    if(emp == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    // Read employee details
    for(i = 0; i < n; i++)
    {
        printf("\nEnter details of employee %d:\n", i + 1);

        printf("Employee Name: ");
        scanf(" %19[^\n]", (emp + i)->name);

        printf("Employee ID: ");
        scanf("%d", &(emp + i)->emp_id);

        printf("Employee Type (0-Full Time, 1-Contract): ");
        scanf("%d", &(emp + i)->type);

        if((emp + i)->type == FULL_TIME)
        {
            printf("Enter Monthly Salary: ");
            scanf("%f", &(emp + i)->pay.salary);
        }
        else if((emp + i)->type == CONTRACT)
        {
            printf("Enter Hourly Rate: ");
            scanf("%f", &(emp + i)->pay.contract_info.hourly_rate);

            printf("Enter Hours Worked: ");
            scanf("%d", &(emp + i)->pay.contract_info.hours_worked);
        }
        else
        {
            printf("Invalid employee type!\n");
            free(emp);
            return 1;
        }
    }

    // Display payslips
    printf("\n========== EMPLOYEE PAYSLIPS ==========\n");

    for(i = 0; i < n; i++)
    {
        printf("\nEmployee Name: %s\n", (emp + i)->name);
        printf("Employee ID: %d\n", (emp + i)->emp_id);

        if((emp + i)->type == FULL_TIME)
        {
            total_pay = (emp + i)->pay.salary;
            printf("Employee Type: Full Time\n");
            printf("Monthly Salary: %.2f\n", total_pay);
        }
        else
        {
            total_pay =
                (emp + i)->pay.contract_info.hourly_rate *
                (emp + i)->pay.contract_info.hours_worked;

            printf("Employee Type: Contract\n");
            printf("Hourly Rate: %.2f\n",
                (emp + i)->pay.contract_info.hourly_rate);

            printf("Hours Worked: %d\n",
                (emp + i)->pay.contract_info.hours_worked);

            printf("Total Pay: %.2f\n", total_pay);
        }

        total_bill = total_bill + total_pay;
    }

    // Display total salary bill
    printf("\n=======================================\n");
    printf("Total Salary Bill = %.2f\n", total_bill);

    // Release allocated memory
    free(emp);
    emp = NULL;

    printf("Memory successfully freed.\n");

    return 0;
}
