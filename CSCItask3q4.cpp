#include <iostream>
#include <iomanip>   // used to format the output (setw, setprecision, fixed)
using namespace std;


// 1. calibrateValue
//    multiplies a value by a calibration factor
//    works for both int and double 

template <typename S>
S calibrateValue(const S &x, char factor) {
    return x * factor;      // returns calibrated value
}


// 2. adjustReading
//    adds an offset to a sensor reading using a pointer

void adjustReading(double *value, double offset = 1.25){
    if (value != nullptr){   // ensures pointer is valid
        *value += offset;     // modifies the original value
    }
}


// 3. clampReading
//    restricts sensor reading between 0 and 100
//    uses reference so original value is modified

void clampReading(double &r){
    if (r < 0.0) {
        r = 0.0;              // clamp to min
    } 
    else if (r > 100.0){
        r = 100.0;            // clamp to max
    }
}


// 4. computeDifference
//    returns the difference between an int and a double
// --------------------------------------------------
double computeDifference(int a, double b){
    return static_cast<double>(a) - b;  // converts int to double before subtraction
}
// main function
int main(){

    // variables to store sensor readings
    int intSensor;
    double doubleSensor;

    // sets output format to fixed decimals and 4 digits precision
    cout << fixed << setprecision(4);


    // 1. reads user input for both sensors
    
    cout << "Enter integer sensor reading: ";
    cin >> intSensor;

    cout << "Enter double sensor reading: ";
    cin >> doubleSensor;


    // 2. calibrates both readings using factor of 2
    
    char factor = 2;

    intSensor = calibrateValue(intSensor, factor);       // calibrate integer
    doubleSensor = calibrateValue(doubleSensor, factor);    // calibrate double

    cout << "\nAfter calibration:\n";
    cout << setw(10) << intSensor    << endl;
    cout << setw(10) << doubleSensor << endl;

    // 3. converts calibrated integer sensor to double
    
    double intAsDouble = static_cast<double>(intSensor);


    // 4. adjusts both sensor readings
    adjustReading(&intAsDouble);        // adds default offset
    adjustReading(&doubleSensor, 3.4);  // adds custom offset

    cout << "\nAfter adjustment:\n";
    cout << setw(10) << intAsDouble  << endl;
    cout << setw(10) << doubleSensor << endl;

    // 5. clamps both adjusted values between 0 and 100
    
    clampReading(intAsDouble);
    clampReading(doubleSensor);

    cout << "\nAfter clamping:\n";
    cout << setw(10) << intAsDouble  << endl;
    cout << setw(10) << doubleSensor << endl;


    // 6. converts the adjusted double back into an integer

    int intFromDouble = static_cast<int>(intAsDouble);

    cout << "\nInteger sensor after converting back from double:\n";
    cout << setw(10) << intFromDouble << endl;

   
    // 7. computes the difference between final integer and clamped double sensor readings

    double diff = computeDifference(intFromDouble, doubleSensor);

    cout << "\nDifference (int - double):\n";
    cout << setw(10) << diff << endl;

    return 0;  
}
