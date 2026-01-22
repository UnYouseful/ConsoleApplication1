#include <iostream>
using namespace std;
#include <vector>

bool even(int num) {
    return (num % 2 == 0) ? true : false;
}
int minimumOperations(vector<int>& nums) {
    int counter=0;
    for (int i = 0;i < nums.size();i++) {
        if (even(nums[i])) {
            (nums[i]%3==0)? counter : counter++;

        }
        else
        {
            counter++;
        }
    }
    return counter;
}
int main() {
    vector <int> nums = { 1,2,3,4 };
    cout << minimumOperations(nums);
}