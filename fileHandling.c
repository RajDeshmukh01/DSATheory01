#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void createFile()
{
    FILE* file = fopen("data.txt", "w");
    if (file == NULL)
    {
        printf("Error: unable to create file.\n");
        return;
    }
    fclose(file);

    char initialContent[200];
    printf("Enter initial content for the file: ");
    clearInputBuffer();
    scanf(" %199[^\n]", initialContent);

    file = fopen("data.txt", "a");
    if (file == NULL)
    {
        printf("Error: unable to open file.\n");
        return;
    }

    fprintf(file, "%s\n", initialContent);
    fclose(file);

    printf("File created successfully.\n");
    printf("Initial content added to the file.\n");
}

void overwriteLine()
{
    FILE* file = fopen("data.txt", "r");
    FILE* tempFile;
    char line[200];
    char newContent[200];
    int lineNumber;
    int currentLine = 1;
    int found = 0;

    if (file == NULL)
    {
        printf("Error: file does not exist.\n");
        return;
    }

    printf("Enter line number to update: ");
    scanf("%d", &lineNumber);

    clearInputBuffer();

    printf("Enter new content for that line: ");
    scanf(" %199[^\n]", newContent);

    tempFile = fopen("temp.txt", "w");
    if (tempFile == NULL)
    {
        printf("Error: unable to create temporary file.\n");
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (currentLine == lineNumber)
        {
            fprintf(tempFile, "%s\n", newContent);
            found = 1;
        }
        else
        {
            fputs(line, tempFile);
        }
        currentLine++;
    }

    fclose(file);
    fclose(tempFile);

    if (found)
    {
        remove("data.txt");
        rename("temp.txt", "data.txt");
        printf("Line updated successfully.\n");
    }
    else
    {
        remove("temp.txt");
        printf("Invalid line number.\n");
    }
}

void updateFile()
{
    FILE* file = fopen("data.txt", "a");
    int numberOfLines;
    char line[200];

    if (file == NULL)
    {
        printf("Error: file does not exist.\n");
        return;
    }

    printf("How many lines do you want to add? ");
    scanf("%d", &numberOfLines);

    clearInputBuffer();

    for (int i = 1; i <= numberOfLines; i++)
    {
        printf("Enter line %d: ", i);
        fgets(line, sizeof(line), stdin);
        fputs(line, file);
    }

    fclose(file);
    printf("Lines added successfully.\n");
}

void replaceWord()
{
    FILE* file = fopen("data.txt", "r");
    FILE* tempFile;
    char line[200];
    char oldWord[50];
    char newWord[50];
    int found = 0;

    if (file == NULL)
    {
        printf("Error: file does not exist.\n");
        return;
    }

    printf("Enter word to replace: ");
    scanf("%49s", oldWord);

    printf("Enter new word: ");
    scanf("%49s", newWord);

    tempFile = fopen("temp.txt", "w");

    if (tempFile == NULL)
    {
        printf("Error: unable to create temporary file.\n");
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        char result[400] = "";
        char word[50];
        int i = 0;
        int j = 0;

        while (line[i] != '\0')
        {
            if (line[i] == ' ' || line[i] == '\n' || line[i] == '\t')
            {
                if (j > 0)
                {
                    word[j] = '\0';

                    if (strcmp(word, oldWord) == 0)
                    {
                        strcat(result, newWord);
                        found = 1;
                    }
                    else
                    {
                        strcat(result, word);
                    }

                    j = 0;
                }

                char ch[2];
                ch[0] = line[i];
                ch[1] = '\0';
                strcat(result, ch);
            }
            else
            {
                word[j++] = line[i];
            }

            i++;
        }

        if (j > 0)
        {
            word[j] = '\0';

            if (strcmp(word, oldWord) == 0)
            {
                strcat(result, newWord);
                found = 1;
            }
            else
            {
                strcat(result, word);
            }
        }

        fputs(result, tempFile);
    }

    fclose(file);
    fclose(tempFile);

    remove("data.txt");
    rename("temp.txt", "data.txt");

    if (found)
        printf("Word replaced successfully.\n");
    else
        printf("Word not found.\n");
}

void readFile()
{
    FILE* file = fopen("data.txt", "r");
    char line[200];

    if (file == NULL)
    {
        printf("Error: file does not exist.\n");
        return;
    }

    printf("\nFile content:\n");

    while (fgets(line, sizeof(line), file) != NULL)
    {
        printf("%s", line);
    }

    fclose(file);
}

void deleteFile()
{
    if (remove("data.txt") == 0)
        printf("Entire file deleted successfully.\n");
    else
        printf("Error: file does not exist.\n");
}

void deleteLine()
{
    FILE* file = fopen("data.txt", "r");
    FILE* tempFile;
    char line[200];
    int lineNumber;
    int currentLine = 1;
    int found = 0;

    if (file == NULL)
    {
        printf("Error: file does not exist.\n");
        return;
    }

    printf("Enter line number to delete: ");
    scanf("%d", &lineNumber);

    tempFile = fopen("temp.txt", "w");

    if (tempFile == NULL)
    {
        printf("Error: unable to create temporary file.\n");
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (currentLine == lineNumber)
        {
            found = 1;
        }
        else
        {
            fputs(line, tempFile);
        }

        currentLine++;
    }

    fclose(file);
    fclose(tempFile);

    if (found)
    {
        remove("data.txt");
        rename("temp.txt", "data.txt");
        printf("Line deleted successfully.\n");
    }
    else
    {
        remove("temp.txt");
        printf("Invalid line number.\n");
    }
}

int main()
{
    int choice;
    char doContinue;

    do
    {
        printf("\n=== File Handling Menu ===\n");
        printf("1. Create file\n");
        printf("2. Read file\n");
        printf("3. Update file\n");
        printf("4. Delete entire file\n");
        printf("5. Delete a line\n");
        printf("6. Overwrite a line\n");
        printf("7. Replace a word\n");
        printf("8. Exit\n");
        printf("Choose: ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createFile();
                break;

            case 2:
                readFile();
                break;

            case 3:
                updateFile();
                break;

            case 4:
                deleteFile();
                break;

            case 5:
                deleteLine();
                break;

            case 6:
                overwriteLine();
                break;

            case 7:
                replaceWord();
                break;

            case 8:
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }

        clearInputBuffer();

        printf("\nDo you want to continue? (y/n): ");
        scanf(" %c", &doContinue);
        if (doContinue != 'y' && doContinue != 'Y' && doContinue != 'n' && doContinue != 'N')
        {
            printf("incorrect input\n");
        }
    } while (doContinue == 'y' || doContinue == 'Y');

    printf("Goodbye!\n");
    return 0;
}