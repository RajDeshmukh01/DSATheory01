#include <iostream>      // Input/Output stream library for print and input operations
#include <map>            // Map container library for key-value pair storage
using namespace std;      // Use standard namespace to avoid writing std::

// ============================================
// WHAT IS A MAP?
// ============================================
// A map is a container that stores key-value pairs.
// - Each key is unique
// - Keys are stored in sorted order
// - Access: map[key] returns the value
// - Declaration: map<dataType_key, dataType_value> name;

int main() {
    // ============================================
    // 1. CREATE AND DECLARE A MAP
    // ============================================
    map<int, string> students;  // Map with int keys and string values
    // Key: student ID (int)
    // Value: student name (string)

    // ============================================
    // 2. INSERT ELEMENTS INTO MAP (METHOD 1: BRACKET NOTATION)
    // ============================================
    students[1] = "Alice";      // Add key=1, value="Alice"
    students[2] = "Bob";        // Add key=2, value="Bob"
    students[3] = "Charlie";    // Add key=3, value="Charlie"
    students[5] = "David";      // Add key=5, value="David" (note: key 4 is skipped)

    // ============================================
    // 3. PRINT ALL ELEMENTS FROM MAP
    // ============================================
    cout << "=== All Students ===" << endl;
    for (auto pair : students) {  // Iterate through each key-value pair in the map
        cout << "ID: " << pair.first   // pair.first = key
             << ", Name: " << pair.second << endl;  // pair.second = value
    }

    // ============================================
    // 4. ACCESS ELEMENTS FROM MAP
    // ============================================
    cout << "\n=== Access Specific Elements ===" << endl;
    cout << "Student with ID 2: " << students[2] << endl;  // Access using key
    cout << "Student with ID 5: " << students[5] << endl;

    // ============================================
    // 5. CHECK IF KEY EXISTS IN MAP
    // ============================================
    cout << "\n=== Check if Key Exists ===" << endl;
    if (students.find(3) != students.end()) {  // find() returns iterator
        cout << "Key 3 exists" << endl;        // students.end() is not found
    }

    if (students.find(4) == students.end()) {  // If key not found
        cout << "Key 4 does not exist" << endl;
    }

    // ============================================
    // 6. INSERT ELEMENTS INTO MAP (METHOD 2: USING insert())
    // ============================================
    students.insert({4, "Eve"});  // Insert using pair syntax
    cout << "\n=== After inserting key 4 ===" << endl;
    cout << "Student with ID 4: " << students[4] << endl;

    // ============================================
    // 7. UPDATE/MODIFY VALUE OF EXISTING KEY
    // ============================================
    cout << "\n=== Update Existing Value ===" << endl;
    cout << "Before: Student ID 2 = " << students[2] << endl;
    students[2] = "Bobby";  // Change value of key 2
    cout << "After: Student ID 2 = " << students[2] << endl;

    // ============================================
    // 8. DELETE/ERASE ELEMENTS FROM MAP
    // ============================================
    cout << "\n=== Before Deletion ===" << endl;
    cout << "Map size: " << students.size() << endl;  // size() returns number of elements
    
    students.erase(5);  // Delete element with key 5
    
    cout << "After deleting key 5:" << endl;
    cout << "Map size: " << students.size() << endl;

    // ============================================
    // 9. MAP SIZE AND EMPTY CHECK
    // ============================================
    cout << "\n=== Map Information ===" << endl;
    cout << "Total students: " << students.size() << endl;
    if (students.empty()) {  // empty() returns true if map has no elements
        cout << "Map is empty" << endl;
    } else {
        cout << "Map is not empty" << endl;
    }

    // ============================================
    // 10. ITERATE USING ITERATORS
    // ============================================
    cout << "\n=== Iterate Using Iterator ===" << endl;
    for (auto it = students.begin(); it != students.end(); it++) {  // it is an iterator
        cout << "ID: " << it->first      // it->first = key
             << ", Name: " << it->second << endl;  // it->second = value
    }

    // ============================================
    // 11. REVERSE ITERATION
    // ============================================
    cout << "\n=== Reverse Iteration ===" << endl;
    for (auto it = students.rbegin(); it != students.rend(); it++) {  // rbegin() and rend() for reverse
        cout << "ID: " << it->first << ", Name: " << it->second << endl;
    }

    // ============================================
    // 12. GET FIRST AND LAST ELEMENTS
    // ============================================
    cout << "\n=== First and Last Elements ===" << endl;
    cout << "First element: Key=" << students.begin()->first   // begin() points to first element
         << ", Value=" << students.begin()->second << endl;
    cout << "Last element: Key=" << students.rbegin()->first   // rbegin() points to last element
         << ", Value=" << students.rbegin()->second << endl;

    // ============================================
    // 13. COUNT OCCURRENCES OF KEY (RETURNS 0 OR 1)
    // ============================================
    cout << "\n=== Count Method ===" << endl;
    cout << "Key 2 count: " << students.count(2) << endl;  // Returns 1 (found) or 0 (not found)
    cout << "Key 10 count: " << students.count(10) << endl;

    // ============================================
    // 14. CLEAR ALL ELEMENTS
    // ============================================
    cout << "\n=== Before Clear ===" << endl;
    cout << "Map size: " << students.size() << endl;
    
    // students.clear();  // Uncomment to delete all elements
    
    cout << "After clear (if executed): Map size would be 0" << endl;

    // ============================================
    // 15. MAP WITH DIFFERENT DATA TYPES
    // ============================================
    cout << "\n=== Map with String Keys ===" << endl;
    map<string, int> ages;  // String keys, int values
    ages["Alice"] = 20;
    ages["Bob"] = 22;
    ages["Charlie"] = 21;
    
    for (auto pair : ages) {
        cout << pair.first << " is " << pair.second << " years old" << endl;
    }

    // ============================================
    // 16. LOWER_BOUND AND UPPER_BOUND
    // ============================================
    cout << "\n=== Lower and Upper Bound ===" << endl;
    auto lower = students.lower_bound(2);   // First element >= key 2
    auto upper = students.upper_bound(3);   // First element > key 3
    
    cout << "lower_bound(2): " << lower->first << endl;
    cout << "upper_bound(3): " << upper->first << endl;

    // ============================================
    // 17. SUMMARY OF COMMON MAP OPERATIONS
    // ============================================
    cout << "\n=== Summary of Map Operations ===" << endl;
    cout << "1. Insert: map[key] = value" << endl;
    cout << "2. Access: map[key]" << endl;
    cout << "3. Erase: map.erase(key)" << endl;
    cout << "4. Find: map.find(key)" << endl;
    cout << "5. Size: map.size()" << endl;
    cout << "6. Clear: map.clear()" << endl;
    cout << "7. Empty: map.empty()" << endl;

    return 0;  // Program ends here
}