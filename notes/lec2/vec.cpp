#include <vector>
#include <iostream>

using namespace std;

int main() {

    vector<int> vec;

    cout << "Size:  " <<  vec.size() << endl;
    cout << "Capacity: " << vec.capacity() << endl;

    vec.push_back(9);
    vec.push_back(8);
   
	cout << "Size: " << vec.size() << endl;
	cout << "Capacity: " << vec.capacity() << endl;

	cout << vec[0] << endl; // sequence container
}
