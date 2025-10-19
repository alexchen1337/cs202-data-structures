// Lab 10: kth smallest numbers
// Name: Alex Chen

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool isMaxHeap(vector<int> v, int i){
    int n = v.size();
    // base case = leaf node
    if (i >= (n - 1) / 2) return true;
    // Dr Plank, checks left and right child if they are greater than root
    if (v[i] >= v[2 * i + 1] && v[i] >= v[2 * i + 2] && isMaxHeap(v, 2 * i + 1) && isMaxHeap(v, 2 * i + 2)) return true; // checks recursively
    return false;
}

int main(int argc, char *argv[]){
    int k; // kth smallest element
    int N; // number of elements
    int num; // initialize to get each number at a time
    int min = 0; // keep track of smallest element
    vector<int> nums; // store numbers of vector

    while (cin >> N >> k){
        nums.resize(0); // reset nums and all elements
        for (int i = 0; i < N; i++){
            cin >> num; // read input for number
            nums.push_back(num); // push_back all elements into numbers
        }
        if (isMaxHeap(nums, 0)) cout << "Y "; // check if nums is a max heap
        else cout << "N ";

        make_heap(nums.begin(), nums.end(), greater<int>{}); // asked Eric Chtilianov how to use make heap
        for (int i = 0; i < k; i++){ // keep finding smallest element until kth element
            pop_heap(nums.begin(), nums.end(), greater<int>{}); // pops to the back of vector
            min = nums.back(); // sets minimum number
            nums.pop_back(); // pops off minimum number
        }
        cout << " " << min << endl;
    }

    return 0;
}