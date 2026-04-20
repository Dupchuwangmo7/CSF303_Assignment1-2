

#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, K;
    cout << "Enter N: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    cout << "Enter K: ";
    cin >> K;

    int totalSubsets = (1 << n);   
    int count = 0;

    cout << "\nAll subsets:" << endl;

    for (int mask = 0; mask < totalSubsets; mask++) {
        vector<int> subset;
        int sum = 0;

        
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {     
                subset.push_back(arr[i]);
                sum += arr[i];
            }
        }

       
        cout << "{ ";
        if (subset.empty()) cout << "empty";
        for (int x : subset) cout << x << " ";
        cout << "} sum=" << sum;

        if (sum % K == 0) {
            cout << " ✓ (divisible by " << K << ")";
            count++;
        }
        cout << endl;
    }

    cout << "\nTotal subsets divisible by " << K << ": " << count << endl;
    return 0;
}