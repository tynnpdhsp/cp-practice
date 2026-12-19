// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;
 
int main() {
    float nang, cao; 
    cin >> nang >> cao;
    
    float BMI = nang / (cao * cao);

    if (BMI < 18.5) {
        cout << "THIEU CAN";
        
    } else if (BMI <= 24.99) {
        cout << "BINH THUONG";
        
    } else if (BMI <= 29.99) {
        cout << "THUA CAN";
        
    } else {
        cout << "BEO PHI";
    }

    return 0;
}