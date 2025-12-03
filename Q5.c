#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define INITIAL_CAPACITY 2
#define MAX_INPUT 1000   

void insertLine(char ***lines, int *count, int *capacity, int index, const char *text);
void deleteLine(char ***lines, int *count, int index);
void printAllLines(char **lines, int count);
void freeAll(char ***lines, int *count, int *capacity);
void shrinkToFit(char ***lines, int *capacity, int count);
void saveToFile(char **lines, int count, const char *filename);
void loadFromFile(char ***lines, int *count, int *capacity, const char *filename);

void *safeMalloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        perror("Memory Allocation Failed");
        exit(1);
    }
    return ptr;
}

void *safeRealloc(void *ptr, size_t size) {
    void *temp = realloc(ptr, size);
    if (!temp) {
        perror("Memory Reallocation Failed");
        exit(1);
    }
    return temp;
}

void insertLine(char ***lines, int *count, int *capacity, int index, const char *text) {
    if (index < 0 || index > *count) {
        printf("Invalid index!\n");
        return;
    }

    if (*count == *capacity) {
        *capacity *= 2;
        *lines = safeRealloc(*lines, (*capacity) * sizeof(char*));
    }

    memmove(&(*lines)[index + 1], &(*lines)[index], (*count - index) * sizeof(char*));

    (*lines)[index] = safeMalloc(strlen(text) + 1);
    strcpy((*lines)[index], text);

    (*count)++;
}

void deleteLine(char ***lines, int *count, int index) {
    if (index < 0 || index >= *count) {
        printf("Invalid index!\n");
        return;
    }

    free((*lines)[index]);

    memmove(&(*lines)[index], &(*lines)[index + 1], (*count - index - 1) * sizeof(char*));

    (*count)--;
}

void printAllLines(char **lines, int count) {
    printf("\n--- TEXT BUFFER ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i, lines[i]);
    }
}

void freeAll(char ***lines, int *count, int *capacity) {
    for (int i = 0; i < *count; i++) {
        free((*lines)[i]);
    }
    free(*lines);

    *lines = NULL;
    *count = 0;
    *capacity = 0;
}

void shrinkToFit(char ***lines, int *capacity, int count) {
    *capacity = count;
    *lines = safeRealloc(*lines, count * sizeof(char*));
}

void saveToFile(char **lines, int count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("File Open Failed");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", lines[i]);
    }

    fclose(fp);
    printf("Saved to file successfully.\n");
}


void loadFromFile(char ***lines, int *count, int *capacity, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("File Open Failed");
        return;
    }

    freeAll(lines, count, capacity);

    *capacity = INITIAL_CAPACITY;
    *count = 0;
    *lines = safeMalloc((*capacity) * sizeof(char*));

    char buffer[MAX_INPUT];

    while (fgets(buffer, sizeof(buffer), fp)) {
        buffer[strcspn(buffer, "\n")] = '\0'; 
        insertLine(lines, count, capacity, *count, buffer);
    }

    fclose(fp);
    printf("File loaded successfully.\n");
}

int main() {
    char **lines = safeMalloc(INITIAL_CAPACITY * sizeof(char*));
    int count = 0;
    int capacity = INITIAL_CAPACITY;

    int choice;
    char text[MAX_INPUT];
    int index;

    while (1) {
        printf("\n===== TEXT EDITOR =====\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Print All Lines\n");
        printf("4. Shrink To Fit\n");
        printf("5. Save to File\n");
        printf("6. Load from File\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                printf("Enter index: ");
                scanf("%d", &index);
                getchar();
                printf("Enter text: ");
                fgets(text, MAX_INPUT, stdin);
                text[strcspn(text, "\n")] = '\0'; 
                insertLine(&lines, &count, &capacity, index, text);
                break;

            case 2:
                printf("Enter index: ");
                scanf("%d", &index);
                deleteLine(&lines, &count, index);
                break;

            case 3:
                printAllLines(lines, count);
                break;

            case 4:
                shrinkToFit(&lines, &capacity, count);
                printf("Shrunk successfully.\n");
                break;

            case 5:
                saveToFile(lines, count, "output.txt");
                break;

            case 6:
                loadFromFile(&lines, &count, &capacity, "output.txt");
                break;

            case 7:
                freeAll(&lines, &count, &capacity);
                printf("Exiting editor.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
