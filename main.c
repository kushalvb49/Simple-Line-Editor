
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 1000
#define MAX_LENGTH 500

char document[MAX_LINES][MAX_LENGTH];
int lineCount = 0;

void readText(char text[]) {
    fgets(text, MAX_LENGTH, stdin);
    text[strcspn(text, "\n")] = '\0';
}

void insertLine() {
    int position;
    char text[MAX_LENGTH];

    printf("Enter line number: ");
    scanf("%d", &position);
    getchar();

    if (position < 1 || position > lineCount + 1 ||
        lineCount >= MAX_LINES) {
        printf("Invalid position or document full!\n");
        return;
    }

    printf("Enter text: ");
    readText(text);

    for (int i = lineCount; i >= position; i--) {
        strcpy(document[i], document[i - 1]);
    }

    strcpy(document[position - 1], text);
    lineCount++;

    printf("Line inserted successfully!\n");
}

void deleteLine() {
    int position;

    printf("Enter line number to delete: ");
    scanf("%d", &position);
    getchar();

    if (position < 1 || position > lineCount) {
        printf("Invalid line number!\n");
        return;
    }

    for (int i = position - 1; i < lineCount - 1; i++) {
        strcpy(document[i], document[i + 1]);
    }

    lineCount--;
    printf("Line deleted successfully!\n");
}

void displayDocument() {
    if (lineCount == 0) {
        printf("Document is empty!\n");
        return;
    }

    printf("\n----- DOCUMENT -----\n");

    for (int i = 0; i < lineCount; i++) {
        printf("%d. %s\n", i + 1, document[i]);
    }
}

void saveFile() {
    FILE *file = fopen("document.txt", "w");

    if (file == NULL) {
        printf("Unable to save file!\n");
        return;
    }

    for (int i = 0; i < lineCount; i++) {
        fprintf(file, "%s\n", document[i]);
    }

    fclose(file);
    printf("Document saved successfully!\n");
}

void loadFile() {
    FILE *file = fopen("document.txt", "r");

    if (file == NULL) {
        printf("No saved document found. Starting empty.\n");
        return;
    }

    lineCount = 0;

    while (lineCount < MAX_LINES &&
           fgets(document[lineCount], MAX_LENGTH, file)) {

        document[lineCount][strcspn(
            document[lineCount], "\n")] = '\0';

        lineCount++;
    }

    fclose(file);
    printf("Document loaded successfully!\n");
}

void searchWord() {
    char word[MAX_LENGTH];
    int found = 0;

    printf("Enter word to search: ");
    readText(word);

    if (word[0] == '\0') {
        printf("Search text cannot be empty!\n");
        return;
    }

    for (int i = 0; i < lineCount; i++) {
        if (strstr(document[i], word) != NULL) {
            printf("Found in line %d: %s\n",
                   i + 1, document[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Word not found!\n");
    }
}

void countWords() {
    int words = 0;

    for (int i = 0; i < lineCount; i++) {
        int insideWord = 0;

        for (int j = 0; document[i][j] != '\0'; j++) {
            if (!isspace((unsigned char)document[i][j])) {
                if (!insideWord) {
                    words++;
                    insideWord = 1;
                }
            } else {
                insideWord = 0;
            }
        }
    }

    printf("Total lines: %d\n", lineCount);
    printf("Total words: %d\n", words);
}

int main() {
    int choice;

    loadFile();

    while (1) {
        printf("\n===== SIMPLE LINE EDITOR =====\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Display Document\n");
        printf("4. Save File\n");
        printf("5. Load File\n");
        printf("6. Search Word\n");
        printf("7. Count Lines and Words\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        getchar();

        switch (choice) {
            case 1: insertLine(); break;
            case 2: deleteLine(); break;
            case 3: displayDocument(); break;
            case 4: saveFile(); break;
            case 5: loadFile(); break;
            case 6: searchWord(); break;
            case 7: countWords(); break;
            case 8:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
