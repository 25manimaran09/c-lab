
#include <stdio.h>
#include <string.h>

#define MAX 100
#define TOTAL 4

struct Voter
{
    int id;
    char name[50];
    int age;
    int voted;
};

struct Candidate
{
    int id;
    char name[50];
    char party[50];
    int votes;
};

struct Voter voters[MAX];

struct Candidate candidates[TOTAL] =
{
    {1, "Arun Kumar", "Party A", 0},
    {2, "Ravi Kumar", "Party B", 0},
    {3, "Karthik", "Party C", 0},
    {4, "Suresh", "Party D", 0}
};

int voterCount = 0;
int totalVotes = 0;
int adminLoggedIn = 0;

// Function Declarations

void title();
void adminLogin();
void voterRegistration();
void castVote();
void viewCandidates();
void viewResults();

// Display Project Title

void title()
{
    printf("\n================================\n");
    printf("        DIGITAL VOTING SYSTEM\n");
    printf("================================\n");
}

// Admin Login Function

void adminLogin()
{
    char password[20];

    printf("\n========== ADMIN LOGIN ==========\n");

    printf("Enter Admin Password: ");
    scanf("%19s", password);

    if (strcmp(password, "admin123") == 0)
    {
        adminLoggedIn = 1;

        printf("\nLogin Successful!\n");
        printf("Welcome Administrator!\n");
    }
    else
    {
        printf("\nInvalid Password!\n");
        printf("Please Try Again.\n");
    }
}

// Voter Registration Function

void voterRegistration()
{
    int id, i;

    printf("\n========== VOTER REGISTRATION ==========\n");

    if (voterCount >= MAX)
    {
        printf("Registration Limit Reached!\n");
        return;
    }

    printf("Enter Voter ID: ");
    scanf("%d", &id);

    for (i = 0; i < voterCount; i++)
    {
        if (voters[i].id == id)
        {
            printf("\nVoter ID Already Exists!\n");
            return;
        }
    }

    voters[voterCount].id = id;

    printf("Enter Voter Name: ");
    scanf(" %49[^\n]", voters[voterCount].name);

    printf("Enter Voter Age: ");
    scanf("%d", &voters[voterCount].age);

    if (voters[voterCount].age < 18)
    {
        printf("\nYou Are Not Eligible To Vote!\n");
        return;
    }

    voters[voterCount].voted = 0;

    voterCount++;

    printf("\n================================\n");
    printf(" REGISTRATION SUCCESSFUL!\n");
    printf("================================\n");

    printf("Voter ID: %d\n", id);
    printf("Name: %s\n", voters[voterCount - 1].name);
    printf("Status: Eligible To Vote\n");
}

// View Candidates Function

void viewCandidates()
{
    int i;

    printf("\n========== CANDIDATE DETAILS ==========\n");

    printf("---------------------------------------\n");
    printf("ID\tNAME\t\tPARTY\n");
    printf("---------------------------------------\n");

    for (i = 0; i < TOTAL; i++)
    {
        printf("%d\t%-15s\t%s\n",
               candidates[i].id,
               candidates[i].name,
               candidates[i].party);
    }

    printf("---------------------------------------\n");
}

// Cast Vote Function

void castVote()
{
    int id, choice, i;
    int found = 0;

    printf("\n========== CAST YOUR VOTE ==========\n");

    printf("Enter Your Voter ID: ");
    scanf("%d", &id);

    for (i = 0; i < voterCount; i++)
    {
        if (voters[i].id == id)
        {
            found = 1;

            if (voters[i].voted == 1)
            {
                printf("\nYou Have Already Voted!\n");
                return;
            }

            printf("\nWelcome %s!\n", voters[i].name);

            viewCandidates();

            printf("\nEnter Candidate ID: ");
            scanf("%d", &choice);

            if (choice >= 1 && choice <= TOTAL)
            {
                candidates[choice - 1].votes++;

                voters[i].voted = 1;

                totalVotes++;

                printf("\n================================\n");
                printf("       VOTE CAST SUCCESSFULLY\n");
                printf("================================\n");

                printf("Thank You For Voting!\n");
            }
            else
            {
                printf("\nInvalid Candidate ID!\n");
                printf("Please Try Again.\n");
            }

            return;
        }
    }

    if (found == 0)
    {
        printf("\nVoter Not Registered!\n");
        printf("Please Register First.\n");
    }
}

// View Election Results Function

void viewResults()
{
    int i;
    int maxVotes = 0;
    int winnerCount = 0;

    if (adminLoggedIn == 0)
    {
        printf("\nAdmin Login Required!\n");
        return;
    }

    printf("\n========== ELECTION RESULTS ==========\n");

    for (i = 0; i < TOTAL; i++)
    {
        printf("\nCandidate ID: %d\n",
               candidates[i].id);

        printf("Candidate Name: %s\n",
               candidates[i].name);

        printf("Political Party: %s\n",
               candidates[i].party);

        printf("Total Votes: %d\n",
               candidates[i].votes);

        printf("--------------------------------\n");

        if (candidates[i].votes > maxVotes)
        {
            maxVotes = candidates[i].votes;
        }
    }

    printf("\n========== FINAL RESULT ==========\n");

    if (totalVotes == 0)
    {
        printf("No Votes Recorded Yet!\n");
        return;
    }

    for (i = 0; i < TOTAL; i++)
    {
        if (candidates[i].votes == maxVotes)
        {
            printf("Winner: %s\n", candidates[i].name);
            printf("Party: %s\n", candidates[i].party);

            winnerCount++;
        }
    }

    if (winnerCount > 1)
    {
        printf("Election Result: TIE!\n");
    }
    else
    {
        printf("Election Result: WINNER DECLARED!\n");
    }

    printf("Maximum Votes: %d\n", maxVotes);
    printf("Total Votes Cast: %d\n", totalVotes);

    printf("================================\n");
}

// Main Function

int main()
{
    int choice;

    do
    {
        title();

        printf("\n1. Admin Login\n");
        printf("2. Voter Registration\n");
        printf("3. Cast Your Vote\n");
        printf("4. View Candidates\n");
        printf("5. View Election Results\n");
        printf("6. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                adminLogin();
                break;

            case 2:
                voterRegistration();
                break;

            case 3:
                castVote();
                break;

            case 4:
                viewCandidates();
                break;

            case 5:
                viewResults();
                break;

            case 6:
                printf("\nThank You For Using The System!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 6);

    return 0;
}
