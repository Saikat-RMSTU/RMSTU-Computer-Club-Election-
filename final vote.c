
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_CANDIDATES 100
#define MAX_POSTS 15
#define MAX_BATCHES 5
#define MAX_PASSWORD_LENGTH 12
#define VOTE_TIME_LIMIT 180 // 180 seconds (3 minutes) time limit for each vote
#define MAX_VOTED_POSTS MAX_POSTS
enum Post {
    President,
    MaleVicePresident,
    FemaleVicePresident,
    GeneralSecretary,
    MaleJointSecretary,
    FemaleJointSecretary,
    PublicationSecretary,
    FinanceSecretary,
    OrganisingSecretary,
    SecretaryOfWelfare,
    BatchExecutive4,
    BatchExecutive5,
    BatchExecutive6,
    BatchExecutive7,
    BatchExecutive8
};

enum Batch {
    Batch4 = 4,
    Batch5,
    Batch6,
    Batch7,
    Batch8
};

struct Candidate {
    char name[100];
    int votes;
    int post;
    int batch;
    int candidate_number;
};

struct Voter {
    char id[100];
    char password[MAX_PASSWORD_LENGTH + 1];
    int has_voted;
    int batch;
    int voted_posts[MAX_VOTED_POSTS];
    time_t session_start_time; // Session start time
    int in_session; // Flag to indicate whether the voter is in an active session
};


struct Candidate* candidates = NULL;
struct Voter* voters = NULL;
int num_candidates = 0;
int num_voters = 0;

char admin_id[100] = "admin";
char admin_password[100] = "password";

char* posts[MAX_POSTS] = {
    "President",
    "Male Vice President",
    "Female Vice President",
    "General Secretary",
    "Male Joint Secretary",
    "Female Joint Secretary",
    "Publication Secretary",
    "Finance Secretary",
    "Organising Secretary",
    "Secretary of Welfare",
    "Batch Executive (4th)",
    "Batch Executive (5th)",
    "Batch Executive (6th)",
    "Batch Executive (7th)",
    "Batch Executive (8th)"
};

// Function declarations
void saveData();
void readData();
int isFirstTimeRun();
void updateData();
void generatePassword(char* password, int length);
void addCandidate(const char* name, int post, int batch);
void addVoter(const char* id, const char* password, int batch);
void registerCandidate();
void registerVoter();
void displayCandidates();
void displayResult();
void vote();
void displayVoters();
void displayNonVoters();
void changeAdminCredentials();
int allPostsVoted(int voterIndex);
int isValidBatch(int batch);
int isValidPost(int post);
int canCandidateRunForPost(int post, int batch);

bool verifyAdminCredentials(const char* entered_id, const char* entered_password);
int verifyAdminPassword(const char* entered_password); // New function for admin password verification
void adminLogin(); // New function for admin login
void adminMenu(); // New function for admin menu
void voterMenu(); // Unchanged function for voter menu
void registrationMenu(); // Unchanged function for registration menu
void mainMenu();

// Error handling for memory allocation
void* safeMalloc(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        printf("Memory allocation failed. Exiting...\n");
        exit(1);
    }
    return ptr;
}

// Free allocated memory
void freeMemory() {
    if (candidates) {
        free(candidates);
        candidates = NULL;
    }
    if (voters) {
        free(voters);
        voters = NULL;
    }
}

int main() {
    srand(time(NULL)); // Initialize random number generator

    readData();

    // Check if it's the first-time run
    if (isFirstTimeRun()) {
        printf("Welcome to the RMSTU Computer Club Election!\n");
        printf("Since this is the first-time run, let's set up a new admin account.\n");

        printf("Enter a new admin ID: ");
        scanf(" %99s", admin_id);

        printf("Enter a new admin password: ");
        scanf(" %99s", admin_password);

        updateData(); // Save the new admin credentials to the file
    } else {
        printf("Welcome to the RMSTU Computer Club Election!\n");
    }

    mainMenu();

    // Deallocate memory
    freeMemory();

    return 0;
}


void saveData() {
    FILE* file = fopen("data.txt", "w");
    if (!file) {
        printf("Error opening data file for writing.\n");
        return;
    }

    // Write admin credentials
    fprintf(file, "%s %s\n", admin_id, admin_password);

    // Write candidates' data
    fprintf(file, "%d\n", num_candidates);
    for (int i = 0; i < num_candidates; i++) {
        fprintf(file, "%s %d %d %d %d\n", candidates[i].name, candidates[i].votes, candidates[i].post, candidates[i].batch, candidates[i].candidate_number);
    }

    // Write voters' data
    fprintf(file, "%d\n", num_voters);
    for (int i = 0; i < num_voters; i++) {
        fprintf(file, "%s %s %d %d\n", voters[i].id, voters[i].password, voters[i].has_voted, voters[i].batch);
    }

    fclose(file);
}

void readData() {
    FILE* file = fopen("data.txt", "r");
    if (!file) {
        printf("Data file not found. Initializing data...\n");
        num_candidates = 0;
        num_voters = 0;
        candidates = NULL;
        voters = NULL;
        return;
    }

    // Read admin credentials
    fscanf(file, "%99s %99s\n", admin_id, admin_password);

    // Read candidates' data
    fscanf(file, "%d\n", &num_candidates);
    candidates = safeMalloc(num_candidates * sizeof(struct Candidate));
    for (int i = 0; i < num_candidates; i++) {
        fscanf(file, "%99s %d %d %d %d\n", candidates[i].name, &candidates[i].votes, &candidates[i].post, &candidates[i].batch, &candidates[i].candidate_number);
    }

    // Read voters' data
    fscanf(file, "%d\n", &num_voters);
    voters = safeMalloc(num_voters * sizeof(struct Voter));
    for (int i = 0; i < num_voters; i++) {
        fscanf(file, "%99s %99s %d %d\n", voters[i].id, voters[i].password, &voters[i].has_voted, &voters[i].batch);
    }

    fclose(file); // Close the file after reading
}

int isFirstTimeRun() {
    FILE* file = fopen("data.txt", "r");
    if (!file) {
        return 1; // If the file does not exist, it's the first-time run
    }
    fclose(file);
    return 0;
}


void updateData() {
    saveData();
}

void generatePassword(char* password, int length) {
    char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int num_chars = strlen(characters);

    for (int i = 0; i < length; i++) {
        password[i] = characters[rand() % num_chars];
    }

    password[length] = '\0'; // Null-terminate the string
}


void addCandidate(const char* name, int post, int batch) {
    struct Candidate* temp = realloc(candidates, (num_candidates + 1) * sizeof(struct Candidate));
    if (temp == NULL) {
        printf("Memory allocation failed. Exiting...\n");
        exit(1);
    }
    candidates = temp;
    strncpy(candidates[num_candidates].name, name, sizeof(candidates[num_candidates].name) - 1);
    candidates[num_candidates].votes = 0;
    candidates[num_candidates].post = post;
    candidates[num_candidates].batch = batch;
    candidates[num_candidates].candidate_number = 1; // Initialize candidate number to 1
    num_candidates++;
}

void addVoter(const char* id, const char* password, int batch) {
    struct Voter* temp = realloc(voters, (num_voters + 1) * sizeof(struct Voter));
    if (temp == NULL) {
        printf("Memory allocation failed. Exiting...\n");
        exit(1);
    }
    voters = temp;
    strncpy(voters[num_voters].id, id, sizeof(voters[num_voters].id) - 1);
    strncpy(voters[num_voters].password, password, sizeof(voters[num_voters].password) - 1);
    voters[num_voters].batch = batch;
    voters[num_voters].has_voted = 0;
    num_voters++;
}

int canCandidateRunForPost(int post, int batch) {
    switch (post) {
        case President:
        case GeneralSecretary:
            return batch == Batch4;
        case MaleJointSecretary:
        case FemaleJointSecretary:
            return batch == Batch5;
        case BatchExecutive4:
            return batch == Batch4;
        case BatchExecutive5:
            return batch == Batch5;
        case BatchExecutive6:
            return batch == Batch6;
        case BatchExecutive7:
            return batch == Batch7;
        case BatchExecutive8:
            return batch == Batch8;
        default:
            return 1; // For all other posts, any batch is allowed
    }
}

void registerCandidate() {
    char name[100];
    int post, batch;

    printf("Enter candidate's name: ");
    scanf(" %99[^\n]", name);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    printf("Posts:\n");
    for (int i = 0; i < MAX_POSTS; i++) {
        printf("%d. %s\n", i + 1, posts[i]);
    }

    printf("Enter post number (1 to %d): ", MAX_POSTS);
    scanf("%d", &post);
    printf("Enter candidate's batch (4 to 8): ");
    scanf("%d", &batch);

    if (!isValidPost(post - 1) || !isValidBatch(batch)) {
        printf("Invalid post number or batch number.\n");
        return;
    }

    if (!canCandidateRunForPost(post - 1, batch)) {
        printf("This candidate cannot run for the selected post based on their batch.\n");
        return;
    }

    addCandidate(name, post - 1, batch);
    candidates[num_candidates - 1].candidate_number = num_candidates; // Increment candidate number after adding the candidate
    updateData(); // Save the updated data to the file
    printf("Candidate registered successfully. Candidate Number: %d\n", candidates[num_candidates - 1].candidate_number);
}


void registerVoter() {
    char id[100], password[MAX_PASSWORD_LENGTH + 1];
    int batch;

    printf("Enter your batch (4 to 8): ");
    scanf("%d", &batch);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (!isValidBatch(batch)) {
        printf("Invalid batch number. Only batches 4 to 8 are allowed.\n");
        return;
    }

    sprintf(id, "RMSTU%02d", num_voters + 1); // Generate ID

    generatePassword(password, MAX_PASSWORD_LENGTH);
    addVoter(id, password, batch);

    // Initialize the voted_posts array for the newly added voter
    for (int i = 0; i < MAX_VOTED_POSTS; i++) {
        voters[num_voters - 1].voted_posts[i] = 0; // Mark all posts as not voted
    }

    updateData(); // Save the updated data to the file
    printf("Voter registered successfully. Your ID is %s and your password is %s. Please keep it safe.\n", id, password);
}

void displayCandidates() {
    printf("Candidates Running for Election:\n");

    for (int i = 0; i < MAX_POSTS; i++) {
        printf("%s:\n", posts[i]);
        int candidateFound = 0;
        int numCandidatesForPost = 0;
        int candidateNumber = 1;

        for (int j = 0; j < num_candidates; j++) {
            if (candidates[j].post == i) {
                candidates[j].candidate_number = candidateNumber; // Adjust candidate number
                printf("%d. %s\n", candidates[j].candidate_number, candidates[j].name);
                candidateNumber++;
                candidateFound = 1;
                numCandidatesForPost++;
            }
        }

        if (!candidateFound) {
            printf("- There are no candidates for this post.\n");
        }

        printf("\n");
    }
}

void displayResult() {
    printf("Election Result:\n");

    printf("%-25s | %-25s | %-10s | %-10s\n", "Post", "Candidate Name", "Votes", "Total Votes");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < MAX_POSTS; i++) {
        int total_votes = 0;
        int winner_votes = -1;
        int winner_index = -1;
        int is_draw = 0; // Flag to check if there is a draw

        printf("%-25s\n", posts[i]);

        for (int j = 0; j < num_candidates; j++) {
            if (candidates[j].post == i) {
                printf("%-25s | %-25s | %-10d | %-10d\n",
                       "", candidates[j].name, candidates[j].votes, candidates[j].votes);
                total_votes += candidates[j].votes;

                if (candidates[j].votes > winner_votes) {
                    winner_votes = candidates[j].votes;
                    winner_index = j;
                    is_draw = 0; // Reset the draw flag
                } else if (candidates[j].votes == winner_votes) {
                    is_draw = 1; // There is a draw
                }
            }
        }

        if (is_draw) {
            printf("%-25s | %-25s | %-10s | %-10s\n",
                   "", "Winner: Draw", "-", winner_votes);
        } else if (winner_index != -1) {
            printf("%-25s | %-25s | %-10s | %-10d\n",
                   "", "Winner: ", candidates[winner_index].name, winner_votes);
        } else {
            printf("%-25s | %-25s | %-10s | %-10d\n",
                   "", "No winner", "-", winner_votes);
        }

        printf("%-25s | %-25s | %-10s | %-10d\n",
               "", "Total Votes", "", total_votes);

        printf("\n");
    }
}


// Function to display time remaining at 1-minute intervals
void displayTimeRemaining(time_t start_time) {
    time_t current_time;
    time(&current_time);
    int seconds_remaining = (int)(VOTE_TIME_LIMIT - difftime(current_time, start_time));

    if (seconds_remaining > 0) {
        int minutes_remaining = seconds_remaining / 60;
        int seconds = seconds_remaining % 60;
        printf("Time remaining: %d minute(s) %d second(s)\n", minutes_remaining, seconds);
    } else {
        printf("Voting time limit exceeded. Your vote cannot be cast.\n");
    }
}
int isSessionActive(struct Voter* voter) {
    if (voter->in_session) {
        time_t current_time;
        time(&current_time);
        int seconds_elapsed = (int)(difftime(current_time, voter->session_start_time));
        return seconds_elapsed <= VOTE_TIME_LIMIT;
    }
    return 0;
}

void vote() {
    char voter_id[100], voter_password[MAX_PASSWORD_LENGTH + 1];
    int voterIndex = -1;

    printf("Enter your voter ID: ");
    scanf(" %99s", voter_id);

    printf("Enter your password: ");
    scanf(" %99s", voter_password);

    // Find the voter index based on ID and password
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].id, voter_id) == 0 && strcmp(voters[i].password, voter_password) == 0) {
            voterIndex = i;
            break;
        }
    }

    if (voterIndex == -1) {
        printf("Invalid voter ID or password.\n");
        return;
    }

    // Check if the voter has already voted
    if (voters[voterIndex].has_voted) {
        printf("You have already voted and cannot vote again.\n");
        return;
    }

    // Check if the voter is already in a session and if the session is active
    if (voters[voterIndex].in_session && !isSessionActive(&voters[voterIndex])) {
        printf("Your session has expired. You can no longer vote.\n");
        return;
    }

    if (!voters[voterIndex].in_session) {
        voters[voterIndex].in_session = 1;
        time(&voters[voterIndex].session_start_time); // Start a new session
    }

    int post;
    int continueVoting = 1;

    while (continueVoting) {
        // Check if the time limit has been exceeded
        time_t current_time;
        time(&current_time);
        int seconds_elapsed = (int)(difftime(current_time, voters[voterIndex].session_start_time));

        if (seconds_elapsed > VOTE_TIME_LIMIT) {
            printf("Voting time limit exceeded. Your vote cannot be cast.\n");
            break; // Exit voting
        }

        // Display time remaining at 1-minute intervals
        if (seconds_elapsed % 60 == 0) {
            int minutes_remaining = (VOTE_TIME_LIMIT - seconds_elapsed) / 60;
            printf("Time remaining: %d minute(s)\n", minutes_remaining);
        }

        printf("Posts:\n");
        for (int i = 0; i < MAX_POSTS; i++) {
            if ((i != BatchExecutive4 && i != BatchExecutive5 && i != BatchExecutive6 && i != BatchExecutive7 && i != BatchExecutive8) || (i == BatchExecutive4 && voters[voterIndex].batch == Batch4) || (i == BatchExecutive5 && voters[voterIndex].batch == Batch5) || (i == BatchExecutive6 && voters[voterIndex].batch == Batch6) || (i == BatchExecutive7 && voters[voterIndex].batch == Batch7) || (i == BatchExecutive8 && voters[voterIndex].batch == Batch8)) {
                if (!voters[voterIndex].voted_posts[i]) {
                    printf("%d. %s\n", i + 1, posts[i]);
                }
            }
        }

        printf("Enter post number to vote for (1 to %d, 0 to exit): ", MAX_POSTS);
        scanf("%d", &post);

        if (post == 0) {
            continueVoting = 0; // Exit voting
        } else if (isValidPost(post - 1) && !voters[voterIndex].voted_posts[post - 1]) {
            int candidate_number;

            printf("Candidates for %s:\n", posts[post - 1]);
            int candidateFound = 0;
            for (int j = 0; j < num_candidates; j++) {
                if (candidates[j].post == post - 1) {
                    printf("%d. %s\n", candidates[j].candidate_number, candidates[j].name);
                    candidateFound = 1;
                }
            }

            if (!candidateFound) {
                printf("- There are no candidates for this post.\n");
                continue;
            }

            printf("Enter candidate number to vote for: ");
            scanf("%d", &candidate_number);

            int candidateIndex = -1;
            for (int j = 0; j < num_candidates; j++) {
                if (candidates[j].post == post - 1 && candidates[j].candidate_number == candidate_number) {
                    candidateIndex = j;
                    break;
                }
            }

            if (candidateIndex == -1) {
                printf("Invalid candidate number.\n");
            } else {
                candidates[candidateIndex].votes++;
                voters[voterIndex].voted_posts[post - 1] = 1;
                printf("Vote cast successfully!\n");
                voters[voterIndex].has_voted = 1;
                updateData(); // Save the updated data to the file
            }
        } else {
            printf("Invalid post number or you have already voted for this post.\n");
        }
    }

    // When the voter has voted for all eligible posts, end the session
    if (allPostsVoted(voterIndex)) {
        voters[voterIndex].in_session = 0;
        printf("You have voted for all eligible posts in this session. Session ended.\n");
    }

    printf("Thank you for voting!\n");
}






void displayVoters() {
    printf("Voters:\n");

    printf("%-10s | %-25s | %-10s | %-10s\n", "ID", "Password", "Batch", "Voted");
    printf("----------------------------------------------\n");

    for (int i = 0; i < num_voters; i++) {
        printf("%-10s | %-25s | %-10d | %-10s\n",
               voters[i].id, voters[i].password, voters[i].batch,
               voters[i].has_voted ? "Yes" : "No");
    }
}

void displayNonVoters() {
    printf("Non-Voters:\n");

    printf("%-10s | %-10s\n", "ID", "Batch");
    printf("---------------------\n");

    for (int i = 0; i < num_voters; i++) {
        if (!voters[i].has_voted) {
            printf("%-10s | %-10d\n", voters[i].id, voters[i].batch);
        }
    }
}

void changeAdminCredentials() {
    char new_admin_id[100], new_admin_password[100];

    printf("Enter new admin ID: ");
    scanf(" %99s", new_admin_id);

    printf("Enter new admin password: ");
    scanf(" %99s", new_admin_password);

    strncpy(admin_id, new_admin_id, sizeof(admin_id) - 1);
    strncpy(admin_password, new_admin_password, sizeof(admin_password) - 1);

    updateData(); // Save the updated data to the file
    printf("Admin credentials updated successfully.\n");
}

int allPostsVoted(int voterIndex) {
    for (int i = 0; i < MAX_POSTS; i++) {
        if (voters[voterIndex].voted_posts[i] == 0) {
            return 0; // If any post is not voted, return false
        }
    }
    return 1; // All posts have been voted for
}

int isValidBatch(int batch) {
    return batch >= Batch4 && batch <= Batch8;
}

int isValidPost(int post) {
    return post >= President && post <= BatchExecutive8;
}

bool verifyAdminCredentials(const char* entered_id, const char* entered_password) {
    return strcmp(admin_id, entered_id) == 0 && strcmp(admin_password, entered_password) == 0;
}

int verifyAdminPassword(const char* entered_password) {
    return strcmp(admin_password, entered_password) == 0;
}

void adminLogin() {
    char entered_id[100];
    char entered_password[100];

    printf("Enter admin ID: ");
    scanf(" %99s", entered_id);

    printf("Enter admin password: ");
    scanf(" %99s", entered_password);

    if (verifyAdminCredentials(entered_id, entered_password)) {
        adminMenu();
    } else {
        printf("Invalid admin credentials.\n");
    }
}

void adminMenu() {
    int choice;

    do {
        printf("\nAdmin Menu:\n");
        printf("1. Change Admin Credentials\n");
        printf("2. Display Candidates\n");
        printf("3. Display Result\n");
        printf("4. Display Voters\n");
        printf("5. Display Non-Voters\n");
        printf("6. Return to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                changeAdminCredentials();
                break;
            case 2:
                displayCandidates();
                break;
            case 3:
                displayResult();
                break;
            case 4:
                displayVoters();
                break;
            case 5:
                displayNonVoters();
                break;
            case 6:
                return;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (choice != 6);
}

void voterMenu() {
    int choice;

    do {
        printf("\nVoter Menu:\n");
        printf("1. Register to Vote\n");
        printf("2. Cast Your Vote\n");
        printf("3. Return to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerVoter();
                break;
            case 2:
                vote();
                break;
            case 3:
                return;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (choice != 3);
}

void registrationMenu() {
    int choice;

    do {
        printf("\nRegistration Menu:\n");
        printf("1. Register Candidate\n");
        printf("2. Register Voter\n");
        printf("3. Return to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerCandidate();
                break;
            case 2:
                registerVoter();
                break;
            case 3:
                return;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (choice != 3);
}

void mainMenu() {
    int choice;

    do {
        printf("\nMain Menu:\n");
        printf("1. Admin Login\n");
        printf("2. Voter Menu\n");
        printf("3. Registration Menu\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                adminLogin();
                break;
            case 2:
                voterMenu();
                break;
            case 3:
                registrationMenu();
                break;
            case 4:
                printf("Exiting the program...\n");
                return;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (choice != 4);
}
