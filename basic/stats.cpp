#include <iostream>
#include <vector>
using namespace std;

void calcStats(const vector<int> &data, int &sum, double &average, int &maxVal, int &minVal)
{
    sum = 0;
    maxVal = data[0];
    minVal = data[0];

    for(int i = 0; i < data.size(); i++){
        sum += data[i];

        if(data[i] >maxVal) maxVal = data[i];
        if(data[i] <minVal) minVal = data[i];
    }
    average = (double)sum / data.size();
}
int main()
{
    vector<int> number = {85, 72, 90, 68, 95, 78};

    int sum, maxVal, minVal;
    double average;

    calcStats(number, sum, average, maxVal, minVal);

    cout << "合計：" << sum << endl;
    cout << "平均：" << average << endl;
    cout << "最大値：" << maxVal << endl;
    cout << "最小値：" << minVal << endl;

    return 0;
}