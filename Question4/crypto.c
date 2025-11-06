#include <string.h>

#define MAX_ENTRIES 50
#define MAX_LEN 200
#define KEY 4

static char entries[MAX_ENTRIES][MAX_LEN];
static int entry_count = 0;

// Encrypt text in-place (Caesar shift)
void encrypt(char *text) {
    for (int i = 0; text[i] != '\0'; i++)
        text[i] = text[i] + KEY;
}

// Decrypt text in-place
void decrypt(char *text) {
    for (int i = 0; text[i] != '\0'; i++)
        text[i] = text[i] - KEY;
}

// Save an encrypted entry into memory
int save_entry(char *text) {
    if (entry_count >= MAX_ENTRIES)
        return -1;
    encrypt(text);
    strcpy(entries[entry_count], text);
    entry_count++;
    return entry_count - 1;
}

// Retrieve and decrypt an entry by index
int get_entry(int index, char *output) {
    if (index < 0 || index >= entry_count)
        return -1;
    strcpy(output, entries[index]);
    decrypt(output);
    return 0;
}

// Get number of stored entries
int total_entries() {
    return entry_count;
}
