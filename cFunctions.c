// Christian A. Wilkins (cwilkin2@umbc.edu/va96371@umbc.edu)
// CMSC 313 Project 4
// Program takes in a number and string, checks that both are valid,
// and edits the string based on the inputed number's summed digits

#include <stdio.h> //printf, scanf
#include <stdlib.h> // dynamic memory allocation
#include <assert.h> // assert
#include <string.h> // string methods
#include <stdbool.h> // bool

// Function definitions

// values struct
// this will help with the frequency calculation
typedef struct {
    char upper;
    char lower;
    int count;
    float freq;
} values;


// reverse
// Reverses and prints given string
void reverse(char* temp){
    char* reversed = (char*)malloc((strlen(temp) + 1) * sizeof(char)); // allocate memory for reversed string

    // loop through string and copy each char to the reversed string
    for (int i = 0; i < strlen(temp); i++){
        reversed[i] = temp[strlen(temp) - i - 1];
    }

    // add null terminator
    reversed[strlen(temp)] = '\0'; 

    // print and properly format
    printf(reversed);
    printf("\n\n");

    // free memory
    free(reversed);
}


// xor_str
// Xors each char in a string by a given number and prints it
void xor_str(char* temp, int result){
    char* xor_string = (char*)malloc((strlen(temp) + 1) * sizeof(char)); // allocate memory for xor string

    // loop through string and xor each character with the result
    for (int i = 0; i < strlen(temp); i++){
        // keep spaces the same
        if (temp[i] == ' '){
            xor_string[i] = ' ';
        }
        else {
            xor_string[i] = temp[i] ^ result;
        }
    }
    // add null terminator to end of string
    xor_string[strlen(temp)] = '\0';

    // print and properly format
    printf("%s\n\n", xor_string);

    // free memory
    free(xor_string);
}


// show_entries
// Displays entries in array
void show_entries(char* arr[]){
    for (int i = 0; i < 10; i++){
        // to make sure the format is the same as the project spec
        printf("Message[%d]: %s\n", i, arr[i]);
    }
    printf("\n");
}


// read_entry
// Takes in a new string and replaces the string at that index in the array
void read_entry(char* arr[]){
    int index = 0;                          // index of the string to be replaced
    int memory_size = 100;                  // initial size of the string
    int size = 0;                           // current size of the string
    bool end_string = false;                // flag to indicate end of string input
    char index_str[2];                      // string to hold the index input

    // get index from user and convert to int
    printf("What string do you want to replace? ");
    fgets(index_str, sizeof(index_str), stdin);
    index = atoi(index_str);
    
    // validate index
    while (index < 0 || index > 9){
        printf("Invalid option! Try again! (Enter a number between 0 - 9)\n");
        fgets(index_str, sizeof(index_str), stdin);
        index = atoi(index_str);
    }

    // remove newline char
    getchar();

    // get new message from user
    printf("Enter the new message: ");
    
    // create string with dynamic memory
    char* new_message = (char*)malloc(100 * sizeof(char));

    // continue looping and resizing until the string is finished
    while (end_string != true) {
        fgets(new_message + size, memory_size - size, stdin);
        size = strlen(new_message);
        
        // check if the last character is a newline character
        if (new_message[size - 1] == '\n') {
            new_message[size - 1] = '\0'; // remove the newline character
            end_string = true;
            break;
        }
    
        // Resize and continue reading
        memory_size *= 2;
        char* temp = realloc(new_message, memory_size);
        new_message = temp;
    }

    // make sure string starts with a capital letter and ends with punctuation 
    char end_char = new_message[strlen(new_message) - 1];
    char start_char = new_message[0];
    if ((start_char >= 'A' && start_char <= 'Z') && (end_char == '.' || end_char == '!' || end_char == '?')){
        free(arr[index]);
        arr[index] = new_message;
    }
    else{
        printf("invalid message, keeping current\n");
        free(new_message);
    }

    printf("\n");
}


// decrypt_entry
// Decrypts each string in the array
void decrypt_entry(char* arr[], int current_max, int thru_loop){
    char alphabet = 'a';            // starting letter
    values alphabet_count[26];      // array of values
    int max_count = 0;              // max count of letters in the string
    char max_letter;                // letter with the max count
    int sec_max_count = 0;          // second max count of letters in the string
    char sec_max_letter;            // letter with the second max count
    values* largest = NULL;         // ptr to largest letter in the array
    values* second_largest = NULL;  // ptr to second largest letter in the array

    // intialize array of values
    for (int i = 0; i < 26; i++){
        alphabet_count[i].lower = alphabet;
        alphabet_count[i].upper = alphabet - 32;
        alphabet++;
    }

    // set freq of each letter
    alphabet_count[0].freq = 8.17; // a
    alphabet_count[1].freq = 1.49; // b
    alphabet_count[2].freq = 2.78; // c
    alphabet_count[3].freq = 4.25; // d
    alphabet_count[4].freq = 12.70; // e
    alphabet_count[5].freq = 2.23; // f
    alphabet_count[6].freq = 2.02; // g
    alphabet_count[7].freq = 6.09; // h
    alphabet_count[8].freq = 6.97; // i
    alphabet_count[9].freq = 0.15; // j
    alphabet_count[10].freq = 0.77; // k
    alphabet_count[11].freq = 4.03; // l
    alphabet_count[12].freq = 2.41; // m
    alphabet_count[13].freq = 6.75; // n
    alphabet_count[14].freq = 7.51; // o
    alphabet_count[15].freq = 1.93; // p
    alphabet_count[16].freq = 0.10; // q
    alphabet_count[17].freq = 5.99; // r
    alphabet_count[18].freq = 6.33; // s
    alphabet_count[19].freq = 9.06; // t
    alphabet_count[20].freq = 2.76; // u
    alphabet_count[21].freq = 0.98; // v
    alphabet_count[22].freq = 2.36; // w
    alphabet_count[23].freq = 0.15; // x
    alphabet_count[24].freq = 1.97; // y
    alphabet_count[25].freq = 0.07; // z

    if (current_max == 0 && thru_loop == 0){
        printf("No strings have been encrypted yet\n\n");
        return;
    }

    // loop through each string
    // if every string has been encrypted, current_max resets to 0 but thru loop is 1 so we should loop through whole list
    int how_far = (thru_loop == 1) ? 10 : current_max;
    for (int i = 0; i < how_far; i++){
        printf("String %d decryption options: \n", i);
        // reset count of each letter
        for (int k = 0; k < 26; k++){
            alphabet_count[k].count = 0;
        }
        max_count = 0;
        sec_max_count = 0;

        // loop through each character in the string
        for (int j = 0; j < strlen(arr[i]); j++){
            // for each char, loop through alphabet to confirm if it is a letter
            for (int k = 0; k < 26; k++){
                // check if the character is a letter
                if (arr[i][j] == alphabet_count[k].upper || arr[i][j] == alphabet_count[k].lower){
                    alphabet_count[k].count++;
                }
            }
        }

        // loop back through array to find the max count and letter 
        for (int k = 0; k < 26; k++){
            // check if the count is greater than the max count
            if (alphabet_count[k].count >= max_count){
                // set second largest and count equal to previous largest letter
                second_largest = largest;
                sec_max_count = max_count;
                sec_max_letter = max_letter; 
                // set largest letter to the current letter
                max_count = alphabet_count[k].count;
                max_letter = alphabet_count[k].lower;
                largest = &alphabet_count[k]; 
            }
        }
        
        // check if frequencies were the same
        if (max_count == sec_max_count){
            if (largest->freq > second_largest->freq){
                max_letter = largest->lower;
                sec_max_letter = second_largest->lower;
            }
            else{
                max_letter = second_largest->lower;
                sec_max_letter = largest->lower;
            }
        }

        // perform proper operation based on max letter
        if (max_letter == 'e' || max_letter == 'E'){
            char* temp = (char*)malloc((strlen(arr[i]) + 1) * sizeof(char)); 
            // copy string to temp and set a pointer to change temp
            strcpy(temp, arr[i]);
            char* temp_ptr = temp;
            reverse(temp_ptr);
            free(temp);
        }
        else{
            int result = max_letter ^ 'e';
            if (result % 2 == 0){
                char* temp = (char*)malloc((strlen(arr[i]) + 1) * sizeof(char)); 
                // copy string to temp and set a pointer to change temp
                strcpy(temp, arr[i]); 
                char* temp_ptr = temp;
                reverse(temp_ptr);
                free(temp);
            }
            else{
                char* temp = (char*)malloc((strlen(arr[i]) + 1) * sizeof(char));
                // copy string to temp and set a pointer to change temp 
                strcpy(temp, arr[i]); 
                char* temp_ptr = temp;
                xor_str(temp_ptr, result);
                free(temp);
            }
        }
    }    
    printf("\n");
}


// free_prog
// Frees memory for each string in the array
void free_prog(char* arr[]){
    for (int i = 0; i < 10; i++){
        if (arr[i] != NULL){
            free(arr[i]);
            arr[i] = NULL;
        }
    }
}