#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>  // For Sleep()
#include <time.h>     // For random numbers

#define MAX 100

// Stack structure
typedef struct {
    char items[MAX][100];
    int top;
} Stack;

// Stack functions
void init(Stack *s) { s->top = -1; }
int isEmpty(Stack *s) { return s->top == -1; }
int isFull(Stack *s) { return s->top == MAX - 1; }
void push(Stack *s, char *url) { if(!isFull(s)) strcpy(s->items[++(s->top)], url); }
char* pop(Stack *s) { if(isEmpty(s)) return NULL; return s->items[(s->top)--]; }

// Clear screen for Dev C++
void clearScreen() { system("cls"); }

// Browser variables
Stack backStack, forwardStack;
char currentPage[100] = "Home";
char bookmarks[MAX][100];
int bookmarkCount = 0;

// Display dynamic Back/Forward/Home buttons
void showNavigationButtons() {
    printf("\nNavigation: ");
    if (isEmpty(&backStack))
        printf("[< Back disabled]  ");
    else
        printf("[< Back]  ");

    if (isEmpty(&forwardStack))
        printf("[> Forward disabled]  ");
    else
        printf("[> Forward]  ");

    printf("[Home]\n");
}

// Display ASCII browser window
void showPage(char *url) {
    clearScreen();
    printf("\n+---------------------------------------+\n");
    printf("|        [TERMINAL BROWSER v1.5]          |\n");
    printf("+-----------------------------------------+\n");
    printf("| Current Page: %-26s |\n", url);
    printf("+-----------------------------------------+\n");
    printf("| 1 - Visit New Page                      |\n");
    printf("| 2 - Go Back                             |\n");
    printf("| 3 - Go Forward                          |\n");
    printf("| 4 - Show Current Page                   |\n");
    printf("| 5 - Add Bookmark                        |\n");
    printf("| 6 - View Bookmarks / Visit              |\n");
    printf("| 7 - Exit Browser                        |\n");
    printf("| 8 - Go Home                             |\n");
    printf("+-----------------------------------------+\n");

    showNavigationButtons();
}

// Progress bar style loading
void loadingAnimation(char *url) {
    printf("\nLoading %s\n[", url);
    int i;
    for (i = 0; i <= 20; i++) {
        printf("#");
        fflush(stdout);
        Sleep(100);
    }
    printf("] Done\n");
    Sleep(200);
}

// Show generic page info
void showPageInfo(char *url) {
    if (strcmp(url, "Home") == 0) {
        // Do nothing for Home page
        return;
    }
    printf("\nNow Visiting: %s\n", url);
    printf("Title: %s Homepage\n", url);
    printf("Description: This is a simulated page for %s.\n", url);
    printf("Links on page: %d\n", rand() % 50 + 5);
    printf("Load Time: %.2f seconds\n", (rand() % 100)/100.0 + 0.5);
}


// Visit a new page
void visitPage() {
    char newUrl[100];
    printf("\nEnter URL to visit: ");
    scanf("%s", newUrl);

    push(&backStack, currentPage);
    strcpy(currentPage, newUrl);
    init(&forwardStack);

    loadingAnimation(currentPage);
    showPage(currentPage);
    showPageInfo(currentPage);
}

// Go back
void goBack() {
    if (isEmpty(&backStack)) {
        printf("\nNo previous page to go back to.\n");
        return;
    }
    push(&forwardStack, currentPage);
    strcpy(currentPage, pop(&backStack));
    showPage(currentPage);
    showPageInfo(currentPage);
}

// Go forward
void goForward() {
    if (isEmpty(&forwardStack)) {
        printf("\nNo forward page to go to.\n");
        return;
    }
    push(&backStack, currentPage);
    strcpy(currentPage, pop(&forwardStack));
    showPage(currentPage);
    showPageInfo(currentPage);
}

// Go Home
void goHome() {
    push(&backStack, currentPage);
    strcpy(currentPage, "Home");
    init(&forwardStack);
    loadingAnimation(currentPage);
    showPage(currentPage);
    showPageInfo(currentPage);
}

// Show current page
void showCurrent() {
    showPage(currentPage);
    showPageInfo(currentPage);
}

// Add bookmark
void addBookmark() {
    if (bookmarkCount < MAX) {
        strcpy(bookmarks[bookmarkCount++], currentPage);
        printf("\nBookmark added: '%s'\n", currentPage);
    } else {
        printf("\nBookmark limit reached!\n");
    }
}

// View bookmarks and visit selected
void viewBookmarks() {
    if (bookmarkCount == 0) {
        printf("\nNo bookmarks yet.\n");
        return;
    }

    printf("\nBookmarks List:\n");
    int i;
    for (i = 0; i < bookmarkCount; i++) {
        printf("%d. %s\n", i + 1, bookmarks[i]);
    }

    int choice;
    printf("\nEnter bookmark number to visit (0 to cancel): ");
    scanf("%d", &choice);

    if (choice > 0 && choice <= bookmarkCount) {
        push(&backStack, currentPage);
        strcpy(currentPage, bookmarks[choice - 1]);
        init(&forwardStack);
        loadingAnimation(currentPage);
        showPage(currentPage);
        showPageInfo(currentPage);
    } else if (choice == 0) {
        printf("\nCancelled.\n");
    } else {
        printf("\nInvalid bookmark number!\n");
    }
}

// Main
int main() {
    srand(time(0)); // Initialize random numbers
    int choice;
    init(&backStack);
    init(&forwardStack);

    showPage(currentPage);

    while (1) {
        printf("\nEnter your choice (1-8): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: visitPage(); break;
            case 2: goBack(); break;
            case 3: goForward(); break;
            case 4: showCurrent(); break;
            case 5: addBookmark(); break;
            case 6: viewBookmarks(); break;
            case 7:
                printf("\nExiting Browser... Goodbye!\n");
                return 0;
            case 8: goHome(); break;
            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
}

