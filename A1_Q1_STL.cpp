

#include <iostream>
#include <vector>
#include <deque>
#include <array>
#include <algorithm>   
#include <numeric>     

using namespace std;


void partA() {
    cout << "=== Part A: Vector (reverse order) ===" << endl;

    int n;
    cout << "Enter N: ";
    cin >> n;

    vector<int> v(n);
    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; i++) cin >> v[i];

    // Reverse using STL reverse()
    reverse(v.begin(), v.end());

    cout << "Reversed: ";
    for (int x : v) cout << x << " ";
    cout << endl;
}


void partB() {
    cout << "\n=== Part B: Deque (push/pop operations) ===" << endl;

    deque<int> dq;

   
    dq.push_back(10);  
    dq.push_back(20);   
    dq.push_front(5);   
    dq.push_back(30);  
    dq.pop_front();     
    dq.push_front(1);   
    dq.pop_front();     

    cout << "Operations performed:" << endl;
    cout << "  push_back(10), push_back(20), push_front(5)" << endl;
    cout << "  push_back(30), pop_front(), push_front(1), pop_front()" << endl;
    cout << "Resulting deque: ";
    for (int x : dq) cout << x << " ";
    cout << endl;
}


void partC() {
    cout << "\n=== Part C: std::array (sum with accumulate) ===" << endl;

   
    array<int, 5> arr = {3, 7, 1, 9, 4};

    cout << "Array elements: ";
    for (int x : arr) cout << x << " ";
    cout << endl;

   
    int total = accumulate(arr.begin(), arr.end(), 0);
    cout << "Sum = " << total << endl;
}

int main() {
    partA();
    partB();
    partC();
    return 0;
}