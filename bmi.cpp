#include <iostream>
#include <string>
using namespace std;

double clacBMI() {
    double height;
    double weight;
    cout << "身長(m):";
    cin >> height;
    cout << "体重(kg)";
    cin >> weight;
    double BMI = weight / (height * height);

    return BMI;
}

void judgeBMI(){
    double BMI = clacBMI();
    cout << "BMI:" << BMI << endl;

    string judge;

    if(BMI >= 30){
        judge = "肥満(2度以上)";
    }else if(BMI >= 25){
        judge = "肥満(1度)";
    }else if(BMI >= 18.5){
        judge = "普通体重";
    }else{
        judge = "低体重";
    }

    cout << "判定：" << judge << endl;
}

int main(){
    judgeBMI();
}