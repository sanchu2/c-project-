
#include <stdio.h>
#include <stdlib.h>

int main() {
    char url[256];
    char command[512];
    int result;

    printf("\n===== GITHUB REPOSITORY PUSHER =====\n");

    // Initialize Git
    printf("\nInitializing Git...\n");
    result = system("git init");

    if (result != 0) {
        printf("Git initialization failed!\n");
        return 1;
    }

    // Add all project files
    printf("\nAdding project files...\n");
    result = system("git add .");

    if (result != 0) {
        printf("Git add failed!\n");
        return 1;
    }

    // Commit files
    printf("\nCommitting files...\n");
    result = system("git commit -m \"Initial commit\"");

    if (result != 0) {
        printf("Commit failed! Check whether there are changes to commit.\n");
        return 1;
    }

    // Set branch
    system("git branch -M main");

    // Get repository URL
    printf("\nEnter GitHub repository URL: ");
    scanf("%255s", url);

    // Configure remote
    snprintf(command, sizeof(command),
             "git remote get-url origin >nul 2>&1");

    if (system(command) == 0) {
        snprintf(command, sizeof(command),
                 "git remote set-url origin \"%s\"", url);
    } else {
        snprintf(command, sizeof(command),
                 "git remote add origin \"%s\"", url);
    }

    result = system(command);

    if (result != 0) {
        printf("Remote configuration failed!\n");
        return 1;
    }

    // Push to GitHub
    printf("\nPushing project to GitHub...\n");

    result = system("git push -u origin main");

    if (result == 0) {
        printf("\nSUCCESS! Project pushed to GitHub.\n");
    } else {
        printf("\nPush failed! Check authentication and repository URL.\n");
    }

    return 0;
}

