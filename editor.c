#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 10000 // 10KB buffer

// Function Prototypes
void loadFile(const char* filename, char* buffer);
void saveFile(const char* filename, const char* buffer);
void appendText(char* buffer);
void overwriteText(char* buffer);
void clearInputBuffer();

int main() {
    char filename[100];
    char buffer[MAX_BUFFER_SIZE] = {0}; // Initialize buffer to all zeros
    int choice;

    printf("--- Simple Command-Line Text Editor ---\n");
    printf("Enter a filename to open or create (e.g., mydoc.txt): ");
    scanf("%99s", filename);
    clearInputBuffer();

    // Load existing content from the file, if any
    loadFile(filename, buffer);

    while (1) {
        printf("\nFile: %s\n", filename);
        printf("------------------------------------\n");
        printf("1. View Content\n");
        printf("2. Append Text\n");
        printf("3. Overwrite Content\n");
        printf("4. Save and Exit\n");
        printf("------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                printf("\n--- File Content ---\n%s\n--------------------\n", buffer);
                break;
            case 2:
                appendText(buffer);
                break;
            case 3:
                overwriteText(buffer);
                break;
            case 4:
                saveFile(filename, buffer);
                printf("File saved successfully. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void loadFile(const char* filename, char* buffer) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("File '%s' not found. A new file will be created on save.\n", filename);
        return;
    }
    // Read the entire file into the buffer
    fread(buffer, 1, MAX_BUFFER_SIZE - 1, file);
    fclose(file);
    printf("File '%s' loaded.\n", filename);
}

void saveFile(const char* filename, const char* buffer) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    fputs(buffer, file);
    fclose(file);
}

void appendText(char* buffer) {
    char tempText[1000];
    printf("Enter text to append (end with an empty line):\n");

    while (fgets(tempText, sizeof(tempText), stdin) && tempText[0] != '\n') {
        // Check for buffer overflow before appending
        if (strlen(buffer) + strlen(tempText) < MAX_BUFFER_SIZE) {
            strcat(buffer, tempText);
        } else {
            printf("Buffer is full. Cannot append more text.\n");
            break;
        }
    }
    printf("Text appended.\n");
}

void overwriteText(char* buffer) {
    char tempText[1000];
    printf("Enter new content (this will replace everything):\n");
    printf("(end with an empty line)\n");

    buffer[0] = '\0'; // Clear the buffer

    while (fgets(tempText, sizeof(tempText), stdin) && tempText[0] != '\n') {
         if (strlen(buffer) + strlen(tempText) < MAX_BUFFER_SIZE) {
            strcat(buffer, tempText);
        } else {
            printf("Buffer is full. Cannot add more text.\n");
            break;
        }
    }
    printf("Content overwritten.\n");
}