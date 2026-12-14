#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD 50
#define MAX_MEANING 256

// BST Node Structure
typedef struct Node {
    char word[MAX_WORD];
    char meaning[MAX_MEANING];
    struct Node *left;
    struct Node *right;
} Node;

// Helper: Convert string to lowercase for consistent alphabetical comparison
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Helper: Create a new BST node
Node* createNode(char *word, char *meaning) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newNode->word, word);
    strcpy(newNode->meaning, meaning);
    newNode->left = newNode->right = NULL;
    return newNode;
}

// ==========================================
// MODULE 1: Word Insertion Module
// ==========================================
Node* insertWord(Node *root, char *word, char *meaning) {
    if (root == NULL) {
        printf("Word '%s' added successfully!\n", word);
        return createNode(word, meaning);
    }

    int cmp = strcmp(word, root->word);
    if (cmp < 0) {
        root->left = insertWord(root->left, word, meaning);
    } else if (cmp > 0) {
        root->right = insertWord(root->right, word, meaning);
    } else {
        printf("Word '%s' already exists! Use the Update module to change its meaning.\n", word);
    }
    return root;
}

// ==========================================
// MODULE 2: Word Search and Meaning Module
// ==========================================
Node* searchWord(Node *root, char *word) {
    if (root == NULL) {
        return NULL;
    }

    int cmp = strcmp(word, root->word);
    if (cmp == 0) {
        return root;
    } else if (cmp < 0) {
        return searchWord(root->left, word);
    } else {
        return searchWord(root->right, word);
    }
}

// ==========================================
// MODULE 3: Update and Delete Module
// ==========================================
void updateMeaning(Node *root, char *word, char *newMeaning) {
    Node *target = searchWord(root, word);
    if (target == NULL) {
        printf("Word '%s' not found in dictionary. Cannot update.\n", word);
    } else {
        strcpy(target->meaning, newMeaning);
        printf("Meaning of '%s' updated successfully!\n", word);
    }
}

// Helper for deletion: Find the leftmost (smallest) node in a subtree
Node* findMinNode(Node *node) {
    Node *current = node;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

Node* deleteWord(Node *root, char *word, int *deletedFlag) {
    if (root == NULL) {
        return NULL;
    }

    int cmp = strcmp(word, root->word);
    if (cmp < 0) {
        root->left = deleteWord(root->left, word, deletedFlag);
    } else if (cmp > 0) {
        root->right = deleteWord(root->right, word, deletedFlag);
    } else {
        *deletedFlag = 1; // Word found and marked for deletion

        // Case 1 & 2: Node with 0 or 1 child
        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }

        // Case 3: Node with 2 children -> Replace with Inorder Successor
        Node *temp = findMinNode(root->right);
        strcpy(root->word, temp->word);
        strcpy(root->meaning, temp->meaning);
        root->right = deleteWord(root->right, temp->word, deletedFlag);
    }
    return root;
}

// ==========================================
// MODULE 4: Dictionary Display Module
// ==========================================
void displayInorder(Node *root) {
    if (root != NULL) {
        displayInorder(root->left);
        printf("%-18s : %s\n", root->word, root->meaning);
        displayInorder(root->right);
    }
}

int countWords(Node *root) {
    if (root == NULL) return 0;
    return 1 + countWords(root->left) + countWords(root->right);
}

void findFirstAndLastWord(Node *root) {
    if (root == NULL) {
        printf("Dictionary is empty!\n");
        return;
    }

    Node *first = root;
    while (first->left != NULL) {
        first = first->left;
    }

    Node *last = root;
    while (last->right != NULL) {
        last = last->right;
    }

    printf("First Word (Alphabetically) : %s\n", first->word);
    printf("Last Word  (Alphabetically) : %s\n", last->word);
}

// Helper: Free all allocated memory before exit
void freeDictionary(Node *root) {
    if (root != NULL) {
        freeDictionary(root->left);
        freeDictionary(root->right);
        free(root);
    }
}

// ==========================================
// MAIN MENU
// ==========================================
int main() {
    Node *root = NULL;
    int choice, deletedFlag;
    char word[MAX_WORD], meaning[MAX_MEANING];

    while (1) {
        printf("\n=== DICTIONARY MANAGEMENT SYSTEM (BST) ===\n");
        printf("1. Insert Word\n");
        printf("2. Search Word\n");
        printf("3. Update Word Meaning\n");
        printf("4. Delete Word\n");
        printf("5. Display Dictionary (Alphabetical + Stats)\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number, buddy.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }
        getchar(); // Consume trailing newline

        switch (choice) {
            case 1:
                printf("Enter word: ");
                fgets(word, MAX_WORD, stdin);
                word[strcspn(word, "\n")] = 0; // Strip newline
                toLowerCase(word);

                printf("Enter meaning: ");
                fgets(meaning, MAX_MEANING, stdin);
                meaning[strcspn(meaning, "\n")] = 0;

                root = insertWord(root, word, meaning);
                break;

            case 2:
                printf("Enter word to search: ");
                fgets(word, MAX_WORD, stdin);
                word[strcspn(word, "\n")] = 0;
                toLowerCase(word);

                Node *res = searchWord(root, word);
                if (res != NULL) {
                    printf("Found -> %s : %s\n", res->word, res->meaning);
                } else {
                    printf("Word '%s' not found in dictionary.\n", word);
                }
                break;

            case 3:
                printf("Enter word to update: ");
                fgets(word, MAX_WORD, stdin);
                word[strcspn(word, "\n")] = 0;
                toLowerCase(word);

                printf("Enter new meaning: ");
                fgets(meaning, MAX_MEANING, stdin);
                meaning[strcspn(meaning, "\n")] = 0;

                updateMeaning(root, word, meaning);
                break;

            case 4:
                printf("Enter word to delete: ");
                fgets(word, MAX_WORD, stdin);
                word[strcspn(word, "\n")] = 0;
                toLowerCase(word);

                deletedFlag = 0;
                root = deleteWord(root, word, &deletedFlag);
                if (deletedFlag) {
                    printf("Word '%s' deleted successfully!\n", word);
                } else {
                    printf("Word '%s' not found.\n", word);
                }
                break;

            case 5:
                if (root == NULL) {
                    printf("Dictionary is empty! Add some words first.\n");
                } else {
                    printf("\n--- Dictionary Entries ---\n");
                    displayInorder(root);
                    printf("--------------------------\n");
                    printf("Total Words : %d\n", countWords(root));
                    findFirstAndLastWord(root);
                }
                break;

            case 6:
                freeDictionary(root);
                printf("Memory freed. Exiting... go study!\n");
                return 0;

            default:
                printf("Invalid choice! Pick between 1 and 6.\n");
        }
    }
}
