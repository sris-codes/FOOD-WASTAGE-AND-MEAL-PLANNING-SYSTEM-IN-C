#include <stdio.h>
#include <string.h>

// Maximum number of food records 
#define MAX 50

// Waste percentage limit for high waste
#define WASTE_LIMIT 15.0

// Arrays to store date  and food name 
char date[MAX][15];
char food[MAX][20];

// Arrays to store prepared , served and leftover portions
int prepared[MAX];
int served[MAX];
int leftover[MAX];

// stores waste percentage

float waste[MAX];

// keeps track of number of records
int count = 0;

// Function Declarations 
void addRecord();
void displayRecords();
void dailySummary();
void suggestQuantity();
void highWaste();

int main()
{
           // Varaible for user's menu choice
    int choice;

    do
    {
// Displaying the main menu 

        printf("\n========================================\n");
        printf(" FOOD WASTE & MEAL PLANNING SYSTEM\n");
        printf("========================================\n");

        printf("1. Add Food Record\n");
        printf("2. Display All Records\n");
        printf("3. Daily Waste Summary\n");
        printf("4. Future Preparation Suggestion\n");
        printf("5. High Waste Report\n");
        printf("6. Exit\n");
// Taking menu choice from the user 

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

// Performing opearation according to user's choice 
        switch(choice)
        {
            case 1:
                addRecord();
                break;

            case 2:
                displayRecords();
                break;

            case 3:
                dailySummary();
                break;

            case 4:
                suggestQuantity();
                break;

            case 5:
                highWaste();
                break;

            case 6:
                printf("\nProgram ended successfully.\n");
                break;

            default:
// Handling invalid menu choice 
                printf("\nInvalid choice. Please enter 1 to 6.\n");
        }

    } while(choice != 6);

    return 0;
}

// FUNCTION TO ADD NEW FOOD RECORD 
void addRecord()
{
    int choice;
// checking If maximujm record limitis  reached 
    if(count >= MAX)
    {
        printf("\nRecord limit reached.\n");
        return;
    }

    printf("\n========== ADD FOOD RECORD ==========\n");

// Taking data as input 

    printf("Enter date (DD/MM/YYYY): ");
    scanf("%s", date[count]);
// Displaying Food items for selection 
    printf("\nSelect Food Item:\n");
    printf("1. Pizza\n");
    printf("2. Pasta\n");
    printf("3. Cold Coffee\n");
    printf("4. Burger\n");

    printf("Enter choice: ");
    scanf("%d", &choice);
 
// Storing selected food item 
    if(choice == 1)
        strcpy(food[count], "Pizza");

    else if(choice == 2)
        strcpy(food[count], "Pasta");

    else if(choice == 3)
        strcpy(food[count], "Cold Coffee");

    else if(choice == 4)
        strcpy(food[count], "Burger");

    else
    {
        printf("\nInvalid food choice.\n");
        return;
    }

    printf("Enter portions prepared: ");
    scanf("%d", &prepared[count]);

    printf("Enter portions served: ");
    scanf("%d", &served[count]);

    if(prepared[count] < 0 || served[count] < 0)
    {
        printf("\nERROR: Portions cannot be negative.\n");
        return;
    }

    if(served[count] > prepared[count])
    {
        printf("\nERROR: Served portions cannot exceed prepared portions.\n");
        return;
    }

    leftover[count] = prepared[count] - served[count];

    if(prepared[count] == 0)
    {
        waste[count] = 0;

        printf("\nNo food was prepared.\n");
    }
    else
    {
        waste[count] =
            ((float)leftover[count] / prepared[count]) * 100;
    }

    printf("\nRecord Added Successfully!\n");

    printf("Food Item : %s\n", food[count]);
    printf("Prepared  : %d portions\n", prepared[count]);
    printf("Served    : %d portions\n", served[count]);
    printf("Leftover  : %d portions\n", leftover[count]);
    printf("Waste     : %.2f%%\n", waste[count]);

    if(waste[count] > WASTE_LIMIT)
    {
        printf("WARNING: High Food Waste!\n");
    }

    count++;
}


void displayRecords()
{
    int i;

    if(count == 0)
    {
        printf("\nNo records available.\n");
        return;
    }

    printf("\n========== ALL CAFE RECORDS ==========\n");

    for(i = 0; i < count; i++)
    {
        printf("\nRecord %d\n", i + 1);

        printf("Date     : %s\n", date[i]);
        printf("Food     : %s\n", food[i]);
        printf("Prepared : %d portions\n", prepared[i]);
        printf("Served   : %d portions\n", served[i]);
        printf("Leftover : %d portions\n", leftover[i]);
        printf("Waste    : %.2f%%\n", waste[i]);

        printf("--------------------------------------\n");
    }
}


void dailySummary()
{
    char searchDate[15];

    int i;
    int found = 0;

    int totalPrepared = 0;
    int totalServed = 0;
    int totalLeftover = 0;

    float totalWaste;

    if(count == 0)
    {
        printf("\nNo records available.\n");
        return;
    }

    printf("\nEnter date (DD/MM/YYYY): ");
    scanf("%s", searchDate);

    printf("\n========== DAILY WASTE SUMMARY ==========\n");

    for(i = 0; i < count; i++)
    {
        if(strcmp(date[i], searchDate) == 0)
        {
            found = 1;

            printf("\n%s\n", food[i]);

            printf("Prepared : %d\n", prepared[i]);
            printf("Served   : %d\n", served[i]);
            printf("Leftover : %d\n", leftover[i]);
            printf("Waste    : %.2f%%\n", waste[i]);

            totalPrepared += prepared[i];
            totalServed += served[i];
            totalLeftover += leftover[i];
        }
    }

    if(found == 0)
    {
        printf("\nNo records found for this date.\n");
        return;
    }

    if(totalPrepared == 0)
    {
        totalWaste = 0;
    }
    else
    {
        totalWaste =
            ((float)totalLeftover / totalPrepared) * 100;
    }

    printf("\n========== DAILY TOTAL ==========\n");

    printf("Total Prepared : %d portions\n", totalPrepared);
    printf("Total Served   : %d portions\n", totalServed);
    printf("Total Leftover : %d portions\n", totalLeftover);
    printf("Overall Waste  : %.2f%%\n", totalWaste);
}


void suggestQuantity()
{
    char name[20];

    int i;
    int totalDemand = 0;
    int records = 0;

    float averageDemand;

    if(count == 0)
    {
        printf("\nNo previous data available.\n");
        return;
    }
// DISPLAYS FUTURE PREPARATION 

    printf("\n========== FUTURE PREPARATION ==========\n");

    printf("Enter food name ");
    printf("(Pizza/Pasta/Cold Coffee/Burger): ");

    scanf(" %[^\n]", name);

    for(i = 0; i < count; i++)
    {
        if(strcmp(food[i], name) == 0)
        {
            totalDemand += served[i];
            records++;
        }
    }

    if(records == 0)
    {
        printf("\nNo previous data available for %s.\n", name);
        return;
    }

    averageDemand = (float)totalDemand / records;

    printf("\nFood Item              : %s\n", name);
    printf("Previous Records       : %d\n", records);
    printf("Total Previous Demand  : %d portions\n", totalDemand);
    printf("Average Demand         : %.2f portions\n", averageDemand);
    printf("Suggested Preparation  : %.0f portions\n", averageDemand);
}


void highWaste()
{
    int i;
    int found = 0;

    if(count == 0)
    {
        printf("\nNo records available.\n");
        return;
    }

// DISPLAYS HIGH WASTE 
    printf("\n========== HIGH WASTE REPORT ==========\n");
    printf("Waste Threshold: %.0f%%\n", WASTE_LIMIT);

    for(i = 0; i < count; i++)
    {
        if(waste[i] > WASTE_LIMIT)
        {
            found = 1;

            printf("\nHIGH WASTE ALERT!\n");

            printf("Date     : %s\n", date[i]);
            printf("Food     : %s\n", food[i]);
            printf("Prepared : %d portions\n", prepared[i]);
            printf("Served   : %d portions\n", served[i]);
            printf("Leftover : %d portions\n", leftover[i]);
            printf("Waste    : %.2f%%\n", waste[i]);

            printf("--------------------------------------\n");
        }
    }

    if(found == 0)
    {
        printf("\nNo high waste records found.\n");
    }
}