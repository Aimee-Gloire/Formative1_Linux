#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <path_to_ELF_file>\n", argv[0]);
        return 1;
    }

    char input_path[256];
    char output_file[256];
    char command[600];  // slightly larger buffer to silence warning

    // Copy the input path safely
    strncpy(input_path, argv[1], sizeof(input_path) - 1);
    input_path[sizeof(input_path) - 1] = '\0';

    // Extract base filename (ignore directory path)
    char *base = strrchr(input_path, '/');
    if (base != NULL)
        base++; // skip '/'
    else
        base = input_path;

    // Create output filename (e.g., ls.txt)
    snprintf(output_file, sizeof(output_file), "%s.txt", base);

    // Build objdump command safely
    int written = snprintf(command, sizeof(command),
        "objdump -d --section=.text \"%s\" > \"%s\" 2>/dev/null",
        input_path, output_file);

    // Check for possible truncation
    if (written < 0 || written >= (int)sizeof(command)) {
        printf("Error: File path too long.\n");
        return 1;
    }

    // Run objdump
    int status = system(command);

    if (status == 0)
        printf("Disassembly of '%s' saved to '%s'\n", input_path, output_file);
    else
        printf("Error: Failed to disassemble '%s'\n", input_path);

    return 0;
}
