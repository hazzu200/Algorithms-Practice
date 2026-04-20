#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<tuple<int,int,int>> customers; // {arrival, departure, original_index}
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        customers.push_back({a, b, i});
    }

    // Sort customers by arrival time
    sort(customers.begin(), customers.end());

    vector<int> roomAssigned(n); // to store room for each original customer
    multiset<pair<int,int>> rooms; // {departure_time, room_number}
    int roomCount = 0;

    for (auto &[arrival, dep, idx] : customers) {
        // Find room whose last departure is <= arrival
        auto it = rooms.lower_bound({arrival, 0});
        if (it == rooms.begin()) {
            // No available room, assign new room
            roomCount++;
            roomAssigned[idx] = roomCount;
        } else {
            // Room available, reuse
            --it;
            roomAssigned[idx] = it->second;
            rooms.erase(it);
        }
        // Insert/update room with new departure time
        rooms.insert({dep, roomAssigned[idx]});
    }

    cout << roomCount << endl;
    for (int i = 0; i < n; i++) {
        cout << roomAssigned[i] << " ";
    }
    cout << endl;

    return 0;
}