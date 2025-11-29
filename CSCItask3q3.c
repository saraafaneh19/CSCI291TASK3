#include <stdio.h>    
#include <string.h>  
#include <ctype.h>   // for isprint() and isdigit()


//checks if the name is valid:
//must not be empty
//must contain only printable characters
//must not contain digits

int valid_name(const char *name){
    if (name[0] == '\0')       // empty string check
        return 0;

    for (int i = 0; name[i] != '\0'; i++){
        unsigned char c = (unsigned char)name[i];

        // reject if character is non printable or a digit
        if (!isprint(c) || isdigit(c)){
            return 0;
        }
    }
    return 1;   // name is valid
}


//checks if markStr is a valid integer:
//must not be empty
//must contain only digits
//converts string to integer if valid

int valid_mark(const char *markStr, int *markOut){
    if (markStr[0] == '\0')    // empty string check
        return 0;

    for (int i = 0; markStr[i] != '\0'; i++){
        if (!isdigit((unsigned char)markStr[i])){
            return 0;         // non digit found, invalid
        }
    }

    //safe to convert to integer
    sscanf(markStr, "%d", markOut);
    return 1;
}

int main(void){

   
    //opens the file
    
    FILE *fp = fopen("students.txt", "r");

    //error handling 
    if (fp == NULL){
        printf("Error opening students.txt\n");
        return 1;
    }

   
   //variable declarations
    
    char line[256];     // holds one full line from the file
    char name[128];     // stores student name
    char markStr[64];   // stores mark as a string

    int validCount = 0;       // number of valid records
    int corruptedCount = 0;  // number of corrupted records
    int mark;                 // integer mark value
    int totalMarks = 0;       // sum of valid marks

    printf("Reading records from students.txt ...\n");

    //reads file line by line
   
    while (fgets(line, sizeof(line), fp) != NULL){

        // try to extract name and mark from the line
        int n = sscanf(line, "%127s %63s", name, markStr);

        
         //record validation:
         //must have both name and mark
         //name must be valid using valid_name()
         //mark must be valid using valid_mark()
        
        
        if (n != 2 || !valid_name(name) ||!valid_mark(markStr, &mark)){
            corruptedCount++;   //if any check fails, corrupted record

            // skips to the next line 
            continue;
        }

        
        //valid record processing
        printf("Valid record: %-10s %3d\n", name, mark);

        validCount++;
        totalMarks += mark;
    }

    //closes the file after reading
    fclose(fp);

    
    //displays final results
    
    printf("\nSummary\n");
    printf("Valid records:     %d\n", validCount);
    printf("Corrupted records: %d\n", corruptedCount);

    // computes and prints average if at least one valid record exists
    if (validCount > 0){
        double average = (double)totalMarks / validCount;
        printf("Average mark of valid records: %.2f\n", average);
    } else{
        printf("No valid records to compute an average\n");
    }

    return 0;
}
