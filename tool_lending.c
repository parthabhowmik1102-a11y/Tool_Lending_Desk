#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TOOLS 100
#define NAME_LEN 80

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    char name[NAME_LEN];
    int available;
    char borrower[NAME_LEN];
    Date dueDate;
    int timesBorrowed;
} Tool;

Tool tools[MAX_TOOLS];
int toolCount = 0;

void readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
}

int readInt(const char *prompt) {
    char line[100];
    char *end;
    long value;
    for (;;) {
        readLine(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (end != line && *end == '\0') return (int)value;
        printf("Please enter a whole number.\n");
    }
}

int isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int validDate(Date d) {
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.year < 1 || d.month < 1 || d.month > 12) return 0;
    if (isLeapYear(d.year)) daysInMonth[1] = 29;
    return d.day >= 1 && d.day <= daysInMonth[d.month - 1];
}

Date readDate(const char *label) {
    Date d;
    for (;;) {
        printf("Enter %s (DD MM YYYY): ", label);
        if (scanf("%d %d %d", &d.day, &d.month, &d.year) == 3 && validDate(d)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            return d;
        }
        printf("Invalid date. Please enter a real date as DD MM YYYY.\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
}

int compareDates(Date a, Date b) {
    if (a.year != b.year) return a.year < b.year ? -1 : 1;
    if (a.month != b.month) return a.month < b.month ? -1 : 1;
    if (a.day != b.day) return a.day < b.day ? -1 : 1;
    return 0;
}

void listTools(void) {
    int i, j, total, available, seen;
    if (toolCount == 0) {
        printf("No tools have been added yet.\n");
        return;
    }
    printf("\nTool inventory (available/total):\n");
    for (i = 0; i < toolCount; i++) {
        seen = 0;
        for (j = 0; j < i; j++) {
            if (strcmp(tools[i].name, tools[j].name) == 0) seen = 1;
        }
        if (seen) continue;
        total = 0;
        available = 0;
        for (j = 0; j < toolCount; j++) {
            if (strcmp(tools[i].name, tools[j].name) == 0) {
                total++;
                if (tools[j].available) available++;
            }
        }
        printf("%s (%d/%d available)\n", tools[i].name, available, total);
        for (j = 0; j < toolCount; j++) {
            if (strcmp(tools[i].name, tools[j].name) == 0 && !tools[j].available) {
                printf("  Borrowed by %s, due %02d %02d %04d\n", tools[j].borrower,
                       tools[j].dueDate.day, tools[j].dueDate.month, tools[j].dueDate.year);
            }
        }
    }
}
void addTool(void) {
    char name[NAME_LEN];
    int added = 0;
    printf("Enter tool names one at a time. Repeat a name to add another copy; blank line finishes.\n");
    while (toolCount < MAX_TOOLS) {
        readLine("Tool name (blank to finish): ", name, sizeof(name));
        if (name[0] == '\0') break;
        strcpy(tools[toolCount].name, name);
        tools[toolCount].available = 1;
        tools[toolCount].borrower[0] = '\0';
        tools[toolCount].timesBorrowed = 0;
        toolCount++;
        added++;
        printf("%s was added.\n", name);
    }
    if (toolCount >= MAX_TOOLS) printf("The tool list is full.\n");
    printf("Added %d tool(s).\n", added);
}

int chooseTool(int requireAvailable) {
    int i, j, choice, count = 0, total, available, seen, selected;
    int choices[MAX_TOOLS];
    if (toolCount == 0) {
        printf("No tools have been added yet.\n");
        return -1;
    }
    printf("\n");
    if (requireAvailable) {
        for (i = 0; i < toolCount; i++) {
            seen = 0;
            for (j = 0; j < i; j++) {
                if (strcmp(tools[i].name, tools[j].name) == 0) seen = 1;
            }
            if (seen) continue;
            total = 0;
            available = 0;
            for (j = 0; j < toolCount; j++) {
                if (strcmp(tools[i].name, tools[j].name) == 0) {
                    total++;
                    if (tools[j].available) available++;
                }
            }
            if (available > 0) {
                choices[count] = i;
                printf("%d. %s (%d/%d available)\n", count + 1, tools[i].name, available, total);
                count++;
            }
        }
        if (count == 0) {
            printf("No tools are currently available.\n");
            return -1;
        }
    } else {
        for (i = 0; i < toolCount; i++) {
            if (!tools[i].available) {
                choices[count] = i;
                printf("%d. %s - borrowed by %s, due %02d %02d %04d\n", count + 1,
                       tools[i].name, tools[i].borrower, tools[i].dueDate.day,
                       tools[i].dueDate.month, tools[i].dueDate.year);
                count++;
            }
        }
        if (count == 0) {
            printf("No tools are currently borrowed.\n");
            return -1;
        }
    }
    for (;;) {
        choice = readInt("Choose a number: ");
        if (choice >= 1 && choice <= count) break;
        printf("Please choose a number from the list.\n");
    }
    selected = choices[choice - 1];
    if (requireAvailable) {
        for (i = 0; i < toolCount; i++) {
            if (strcmp(tools[i].name, tools[selected].name) == 0 && tools[i].available)
                return i;
        }
    }
    return selected;
}
void deleteTool(void) {
    int index, i;
    index = chooseTool(1);
    if (index < 0) return;
    if (!tools[index].available) {
        printf("Cannot delete %s because it is currently borrowed. Return it first.\n", tools[index].name);
        return;
    }
    printf("Deleted %s from the tool list.\n", tools[index].name);
    for (i = index; i < toolCount - 1; i++) tools[i] = tools[i + 1];
    toolCount--;
}
void lendTool(void) {
    int index;
    char borrower[NAME_LEN];
    index = chooseTool(1);
    if (index < 0) return;
    readLine("Enter the neighbour's name: ", borrower, sizeof(borrower));
    if (borrower[0] == '\0') {
        printf("Borrower's name cannot be empty. Loan was not recorded.\n");
        return;
    }
    tools[index].dueDate = readDate("return date");
    strcpy(tools[index].borrower, borrower);
    tools[index].available = 0;
    tools[index].timesBorrowed++;
    printf("%s was lent to %s.\n", tools[index].name, borrower);
}

void returnTool(void) {
    int index = chooseTool(0);
    if (index < 0) return;
    if (tools[index].available) {
        printf("%s is already marked as available.\n", tools[index].name);
        return;
    }
    printf("Returned: %s from %s.\n", tools[index].name, tools[index].borrower);
    tools[index].available = 1;
    tools[index].borrower[0] = '\0';
}

void listOverdue(void) {
    time_t now = time(NULL);
    struct tm *localDate = localtime(&now);
    Date today;
    int i, found = 0;
    if (toolCount == 0) {
        printf("No tools have been added yet.\n");
        return;
    }
    if (localDate == NULL) {
        printf("Could not read the computer's current date.\n");
        return;
    }
    today.day = localDate->tm_mday;
    today.month = localDate->tm_mon + 1;
    today.year = localDate->tm_year + 1900;
    printf("\nChecking overdue tools as of %02d %02d %04d:\n", today.day, today.month, today.year);
    for (i = 0; i < toolCount; i++) {
        if (!tools[i].available && compareDates(tools[i].dueDate, today) < 0) {
            printf("- %s, borrowed by %s, due %02d %02d %04d\n", tools[i].name,
                   tools[i].borrower, tools[i].dueDate.day, tools[i].dueDate.month,
                   tools[i].dueDate.year);
            found = 1;
        }
    }
    if (!found) printf("There are no overdue tools.\n");
}
void showMostBorrowed(void) {
    int i, maxCount = 0, found = 0;
    for (i = 0; i < toolCount; i++) {
        if (tools[i].timesBorrowed > maxCount) maxCount = tools[i].timesBorrowed;
    }
    if (maxCount == 0) {
        printf("No tools have been borrowed yet.\n");
        return;
    }
    printf("Most borrowed tool(s), borrowed %d time(s):\n", maxCount);
    for (i = 0; i < toolCount; i++) {
        if (tools[i].timesBorrowed == maxCount) {
            printf("- %s\n", tools[i].name);
            found = 1;
        }
    }
    (void)found;
}

int main(void) {
    int choice, i, copy;
    const char *sampleTools[] = {"Ladder", "Electric drill", "Hammer", "Screwdriver set", "Garden shovel"};
    for (i = 0; i < 5; i++) {
        for (copy = 0; copy < 5; copy++) {
            strcpy(tools[toolCount].name, sampleTools[i]);
            tools[toolCount].available = 1;
            tools[toolCount].borrower[0] = '\0';
            tools[toolCount].timesBorrowed = 0;
            toolCount++;
        }
    }
    printf("Community Tool Lending Desk\n");
    printf("Five copies of each sample tool have been added. You can add or delete copies from the menu.\n");
    do {
        printf("\n1. Add multiple tools\n");
        printf("2. Lend a tool\n");
        printf("3. Return a tool\n");
        printf("4. List overdue tools\n");
        printf("5. Show most-borrowed tool\n");
        printf("6. List all tools\n");
        printf("7. Delete a tool\n");
        printf("0. Exit\n");
        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: addTool(); break;
            case 2: lendTool(); break;
            case 3: returnTool(); break;
            case 4: listOverdue(); break;
            case 5: showMostBorrowed(); break;
            case 6: listTools(); break;
            case 7: deleteTool(); break;
            case 0: printf("Goodbye.\n"); break;
            default: printf("Please choose a listed option.\n");
        }
    } while (choice != 0);
    return 0;
}
