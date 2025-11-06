#include <stdio.h>
#include <string.h>

// Declarations of library functions
int save_entry(char *text);
int get_entry(int index, char *output);
int total_entries();

// Verify user password (very simple for demonstration)
int verify_password() {
    char password[20];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';
    return strcmp(password, "secret") == 0;  // expected password
}

int main() {
    char choice[10];
    char text[200];
    char decrypted[200];
    int id;

    while (1) {
        printf("\n=== Diary Menu ===\n");
        printf("1. Add Entry\n");
        printf("2. View Entry\n");
        printf("3. List Entries\n");
        printf("4. Exit\n");
        printf("Choose: ");
        fgets(choice, sizeof(choice), stdin);

        if (choice[0] == '1') {
            printf("Write entry: ");
            fgets(text, sizeof(text), stdin);
            text[strcspn(text, "\n")] = '\0';
            int result = save_entry(text);
            if (result >= 0)
                printf("Entry saved (ID: %d)\n", result);
            else
                printf("Error: Storage full.\n");

        } else if (choice[0] == '2') {
            printf("Enter entry ID: ");
            scanf("%d", &id);
            getchar();  // clear leftover newline

            if (!verify_password()) {
                printf("Incorrect password.\n");
                continue;
            }

            if (get_entry(id, decrypted) == 0)
                printf("Decrypted Entry [%d]: %s\n", id, decrypted);
            else
                printf("Invalid entry ID.\n");

        } else if (choice[0] == '3') {
            printf("Total entries stored: %d\n", total_entries());

        } else if (choice[0] == '4') {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}
