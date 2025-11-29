#include <stdio.h>
#include <string.h>

#define MAX_CURR 3 //number of iinternational currencies
#define MAX_AMT 5000.0   // bank exchange limit (in aed)

// function prototype
void curr_change(float amCur1, float amMax, float excRate, float *amCur2, float *leftOver);

int main(){
    char localCurrency[] = "AED";

    char currencies[MAX_CURR][10] = {"USD", "EUR", "GBP"}; //storing currencies as strings
    float buyRates[MAX_CURR]  = {0.27, 0.25, 0.21};  // local to foreign 
    float sellRates[MAX_CURR] = {3.67, 4.00, 4.60}; // foreign to local
    
    //declaring variables
    float amount, converted, leftover;
    char from[10], to[10]; //currencies entered by the user
    int index = -1; //to locate currency in array
    float rate = 0; //exchange rate

    // user input
    printf("Enter money amount: ");
    scanf("%f", &amount);

    printf("Enter source currency: ");
    scanf("%s", from);

    printf("Enter target currency: ");
    scanf("%s", to);

    // finding currency index
    //loops through currency list, compares strings using strcmp, finds matching currency index
    
    for (int i = 0; i < MAX_CURR; i++){
        if (strcmp(from, currencies[i]) == 0 || strcmp(to, currencies[i]) == 0) {
            index = i;
            break;
        }
    }

    // if the user enters a negative amount or zero it prints an error massege
    if (amount <= 0) {
        printf("Invalid amount\n");
        return 0;
    }
    // if the user enters an invalid currency it prints an error message
    if (index == -1) {
        printf("Invalid currency selection\n");
        return 0;
    }
// this only lets the user exchange local to foreign and vise versa (prevents foreign to foreign exchange)
    if (strcmp(from, localCurrency) == 0){
        rate = buyRates[index];
    } else if (strcmp(to, localCurrency) == 0) {
        rate = sellRates[index];
    } else {
        printf("Only exchanges with local currency allowed\n");
        return 0;
    }

    // function call
    curr_change(amount, MAX_AMT, rate, &converted, &leftover); 

    // output
    printf("\nExchange Rate: %.2f\n", rate);
    printf("Converted Amount: %.2f %s\n", converted, to);
    printf("Leftover Amount: %.2f %s\n", leftover, from);
    printf("Bank Exchange Cap: %.2f %s\n", MAX_AMT, localCurrency);

    return 0;
}

// function definition 

void curr_change(float amCur1, float amMax, float excRate, float *amCur2, float *leftOver) {
    if (amCur1 > amMax) {
        *amCur2 = amMax * excRate;
        *leftOver = amCur1 - amMax;  //if the user exceeds bank limit, only amMax is converted and the rest is returned as leftover
    } else {
        *amCur2 = amCur1 * excRate;
        *leftOver = 0;
    }
}
