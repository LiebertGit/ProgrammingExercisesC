#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


/*
 * A node in the doubly linked list.
 *
 * text  -> dynamically allocated string containing one sentence
 * prev  -> pointer to the previous node
 * next  -> pointer to the next node
 */
typedef struct TextNode {
    char *text;
    struct TextNode *prev;
    struct TextNode *next;
} TextNode;


/* Function prototypes */
TextNode *parseText(char *input);
void freeList(TextNode *head);


int main (){

    /* Dynamically growing buffer containing the complete input */
    char *input = NULL;

    /* Temporary buffer used to read input line by line */
    char line[2000];

    /* Number of characters currently stored in input */
    size_t inputLength = 0;


    /*
     * Explain how the user should terminate the input.
     */
    printf("Enter your text (2000 char buffer).\n");
    printf("Linux/macOS: Ctrl+D when finished.\n");
    printf("Windows: Ctrl+Z, then Enter when finished.\n\n");


    /*
     * Read the input one line at a time.
     *
     * realloc() increases the size of input so that the
     * newly read line can be appended.
     */
    while(fgets(line, sizeof(line), stdin) != NULL){

        /* Determine how many characters were read */
        size_t lineLength = strlen(line);

        /*
         * Increase the input buffer:
         *
         * inputLength -> existing characters
         * lineLength  -> new characters
         * +1          -> terminating '\0'
         */
        char *temp = realloc(input, inputLength + lineLength +1);

        /*
         * If realloc() fails, release the memory we already
         * allocated and terminate the program.
         */
        if(temp == NULL){
            free(input);
            return 1;
        }

        /* Use the newly allocated memory */
        input = temp;

        /*
         * Append the newly read line to the end of input.
         */
        memcpy(input + inputLength, line, lineLength);

        /* Update the total input length */
        inputLength += lineLength;

        /* Add the string terminator */
        input[inputLength] = '\0';
    }

    printf("\n");


    /*
     * If the user entered no input, input is still NULL.
     * There is nothing to parse.
     */
    if (input == NULL) {
        return 0;
    }


    /*
     * Parse the complete input into a doubly linked list.
     *
     * head points to the first node.
     */
    TextNode *head = parseText(input);


    /*
     * Traverse the linked list and print every sentence.
     */
    TextNode *current = head;

    while(current != NULL){
        printf("\n");
        printf("%s\n", current->text);

        /*
         * Save the next node before freeing the current node.
         * After free(), current can no longer be accessed.
         */
        TextNode *next = current->next;

        /* Free the dynamically allocated sentence */
        free(current->text);

        /* Free the node itself */
        free(current);

        /* Continue with the next node */
        current = next;
    }


    /*
     * Free the original input buffer.
     */
    free(input);

    return 0;
}


/*
 * Parse the input string into a doubly linked list.
 *
 * A new node is created whenever one of these characters
 * is encountered:
 *
 *     . ! ? ;
 *
 * The remaining text after the last punctuation mark is
 * also added as a node.
 */
TextNode *parseText(char *input){

    /*
     * start points to the beginning of the text that
     * will become the next node.
     */
    char *start = input;

    /* First node in the list */
    TextNode *head = NULL;

    /* Last node in the list */
    TextNode *tail = NULL;


    /*
     * Walk through the input character by character.
     */
    for (char *c = input; *c != '\0'; c++){

        /*
         * Check whether the current character marks
         * the end of a sentence.
         */
        if (*c == '.' || *c == '!' ||
            *c == '?' || *c == ';'){

            /*
             * Calculate the length from start through
             * the punctuation character.
             *
             * +1 includes the punctuation itself.
             */
            size_t length = c - start +1;


            /* Allocate memory for the new node */
            TextNode *node = malloc(sizeof(TextNode));

            /*
             * If allocation fails, free all nodes
             * already created.
             */
            if(node == NULL){
                freeList(head);
                return NULL;
            }


            /*
             * Allocate enough memory for the sentence
             * plus the terminating '\0'.
             */
            node->text = malloc(length +1);

            if(node->text == NULL){
                free(node);
                freeList(head);
                return NULL;
            }


            /*
             * Copy the sentence into the newly allocated
             * memory.
             */
            memcpy(node->text, start, length);

            /* Terminate the string */
            node->text[length] = '\0';


            /*
             * Initially the node has no neighbours.
             */
            node->prev = NULL;
            node->next = NULL;


            /*
             * Add the node to the linked list.
             *
             * If this is the first node, it becomes head.
             * Otherwise, append it after tail.
             */
            if(head == NULL){
                head = node;
            } else {
                tail->next = node;
                node->prev = tail;
            }

            /* The newly created node is now the last node */
            tail = node;


            /*
             * Start the next sentence immediately after
             * the punctuation.
             */
            start = c + 1;


            /*
             * Skip whitespace between sentences.
             *
             * This removes spaces, tabs and newlines from
             * the beginning of the next node.
             */
            while (isspace((unsigned char)*start)) {
                start++;
            }
        }
    }


    /*
     * If there is still text after the last punctuation mark,
     * create one final node for it.
     *
     * This handles input such as:
     *
     *     "Hello. This has no punctuation at the end"
     */
    if (*start != '\0') {

        /* Length of the remaining text */
        size_t length = strlen(start);


        /* Allocate the new node */
        TextNode *node = malloc(sizeof(TextNode));

        if(node == NULL) {
            freeList(head);
            return NULL;
        }


        /* Allocate memory for the text + '\0' */
        node->text = malloc(length +1);

        if(node->text == NULL) {
            free(node);
            freeList(head);
            return NULL;
        }


        /* Copy the remaining text */
        memcpy(node->text, start, length);

        /* Terminate the string */
        node->text[length] = '\0';


        /* Initialize the node's links */
        node->prev = NULL;
        node->next = NULL;


        /*
         * Append the final node to the list.
         */
        if(head == NULL){
            head = node;
        } else {
            tail->next = node;
            node->prev = tail;
        }

        tail = node;
    }


    /* Return the first node of the linked list */
    return head;
}


/*
 * Free every node in the linked list.
 *
 * Each node contains two separate allocations:
 *
 *     node
 *     node->text
 *
 * Therefore both must be freed.
 */
void freeList(TextNode *head) {

    TextNode *current = head;

    while (current != NULL){

        /*
         * Save the next node before freeing current.
         */
        TextNode *next = current->next;

        /* Free the sentence */
        free(current->text);

        /* Free the node */
        free(current);

        /* Move to the next node */
        current = next;
    }
}