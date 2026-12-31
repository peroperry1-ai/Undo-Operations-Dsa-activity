#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1000

// Enum to represent the type of edit operation
typedef enum {
    OP_WRITE,
    OP_DELETE
} OperationType;

// Stack Node structure
typedef struct Node {
    OperationType op;
    char *data;          // Dynamically allocated substring
    struct Node *next;
} Node;

// Stack ADT structure
typedef struct {
    Node *top;
    int size;
} UndoStack;

// Text Editor structure
typedef struct {
    char buffer[MAX_BUFFER];
    int length;
    UndoStack *undoStack;
} TextEditor;

// --- Stack Operations ---

UndoStack* createStack() {
    UndoStack *stack = (UndoStack*)malloc(sizeof(UndoStack));
    stack->top = NULL;
    stack->size = 0;
    return stack;
}

int isEmpty(UndoStack *stack) {
    return stack->top == NULL;
}

// Push operation onto the stack: O(1)
void push(UndoStack *stack, OperationType op, const char *data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->op = op;
    
    // Allocate memory for the substring and copy it
    newNode->data = (char*)malloc(strlen(data) + 1);
    strcpy(newNode->data, data);
    
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size++;
}

// Pop the top node from the stack: O(1)
Node* pop(UndoStack *stack) {
    if (isEmpty(stack)) {
        return NULL;
    }
    Node *temp = stack->top;
    stack->top = stack->top->next;
    stack->size--;
    return temp;
}

// --- Text Editor Operations ---

TextEditor* createEditor() {
    TextEditor *editor = (TextEditor*)malloc(sizeof(TextEditor));
    editor->buffer[0] = '\0';
    editor->length = 0;
    editor->undoStack = createStack();
    return editor;
}

// Write text to the buffer: O(K)
void writeText(TextEditor *editor, const char *text) {
    int k = strlen(text);
    if (editor->length + k >= MAX_BUFFER) {
        printf("Error: Buffer Overflow!\n");
        return;
    }
    
    strcat(editor->buffer, text);
    editor->length += k;
    
    push(editor->undoStack, OP_WRITE, text);
    printf("WRITE '%s' \t-> Buffer: \"%s\"\n", text, editor->buffer);
}

// Delete 'count' characters from the end: O(K)
void deleteText(TextEditor *editor, int count) {
    if (count <= 0 || editor->length == 0) {
        return;
    }
    if (count > editor->length) {
        count = editor->length;
    }
    
    // Extract the substring being deleted so we can restore it on undo
    char *deletedStr = (char*)malloc(count + 1);
    int startIdx = editor->length - count;
    strcpy(deletedStr, &editor->buffer[startIdx]);
    
    // Truncate the buffer
    editor->buffer[startIdx] = '\0';
    editor->length -= count;
    
    push(editor->undoStack, OP_DELETE, deletedStr);
    printf("DELETE %d ('%s') \t-> Buffer: \"%s\"\n", count, deletedStr, editor->buffer);
    
    free(deletedStr); // Free temporary buffer (push made its own copy)
}

// Undo the last operation: O(K)
void undo(TextEditor *editor) {
    if (isEmpty(editor->undoStack)) {
        printf("UNDO \t\t-> Stack Underflow: Nothing to undo!\n");
        return;
    }
    
    Node *lastAction = pop(editor->undoStack);
    int k = strlen(lastAction->data);
    
    if (lastAction->op == OP_WRITE) {
        // Reverse a WRITE by truncating the last 'k' characters
        editor->length -= k;
        editor->buffer[editor->length] = '\0';
        printf("UNDO (WRITE) \t-> Buffer: \"%s\"\n", editor->buffer);
    } 
    else if (lastAction->op == OP_DELETE) {
        // Reverse a DELETE by appending the deleted characters back
        strcat(editor->buffer, lastAction->data);
        editor->length += k;
        printf("UNDO (DELETE) \t-> Buffer: \"%s\"\n", editor->buffer);
    }
    
    // Free memory of the popped node and its stored string
    free(lastAction->data);
    free(lastAction);
}

// Clean up all remaining allocated memory
void freeEditor(TextEditor *editor) {
    while (!isEmpty(editor->undoStack)) {
        Node *temp = pop(editor->undoStack);
        free(temp->data);
        free(temp);
    }
    free(editor->undoStack);
    free(editor);
}

// --- Driver Code ---
int main() {
    TextEditor *editor = createEditor();

    writeText(editor, "Data");
    writeText(editor, " Structures");
    deleteText(editor, 5);        // Deletes "tures"
    writeText(editor, "ure");

    printf("\n--- Executing Undo Operations ---\n");
    undo(editor);                 // Undoes WRITE "ure"
    undo(editor);                 // Undoes DELETE "tures"
    undo(editor);                 // Undoes WRITE " Structures"
    undo(editor);                 // Undoes WRITE "Data"
    undo(editor);                 // Underflow check

    freeEditor(editor);
    return 0;
}
