#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>

using namespace std;

// Disjoint Set (Union-Find)
class DisjointSet {
    vector<int> parent;
public:
    DisjointSet(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]); // Path compression
        return parent[x];
    }

    void unite(int x, int y) {
        int px = find(x);
        int py = find(y);
        if (px != py)
            parent[py] = px; // Union
    }
};

int main() {
    int n, roomCapacity, conflictCount;

    // --- Input Section ---
    cout << "Enter number of students: ";
    cin >> n;

    cout << "Enter room capacity: ";
    cin >> roomCapacity;

    cout << "Enter number of conflict pairs: ";
    cin >> conflictCount;

    vector<pair<int, int>> conflictPairs;
    cout << "Enter " << conflictCount << " conflict pairs (e.g. 0 1):\n";
    for (int i = 0; i < conflictCount; i++) {
        int a, b;
        cin >> a >> b;
        if (a >= 0 && a < n && b >= 0 && b < n)
            conflictPairs.push_back({a, b});
        else
            cout << "Invalid student ID in pair: " << a << " " << b << ". Skipped.\n";
    }

    // --- DSU Setup ---
    DisjointSet ds(n);
    for (auto& pair : conflictPairs) {
        ds.unite(pair.first, pair.second);
    }

    // Group students by DSU root
    unordered_map<int, vector<int>> groups;
    for (int i = 0; i < n; i++) {
        groups[ds.find(i)].push_back(i);
    }

    // --- Room Allocation ---
    vector<vector<int>> rooms;

    for (auto& group : groups) {
        vector<int>& students = group.second;

        for (int student : students) {
            bool placed = false;

            // Try to place in an existing room
            for (auto& room : rooms) {
                set<int> groupIDs;
                for (int sid : room)
                    groupIDs.insert(ds.find(sid));

                if (room.size() < roomCapacity && groupIDs.find(ds.find(student)) == groupIDs.end()) {
                    room.push_back(student);
                    placed = true;
                    break;
                }
            }

            // If no room found, create new
            if (!placed) {
                rooms.push_back({student});
            }
        }
    }

    // --- Output Section ---
    cout << "\nSeat Allotment:\n";
    for (int i = 0; i < rooms.size(); i++) {
        cout << "Room " << i + 1 << ": ";
        for (int student : rooms[i])
            cout << student << " ";
        cout << endl;
    }

    return 0;
}
