#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

int main() {
    // 1. Create vectors
    vector<int> numbers;                 // empty integer vector
    vector<string> words = {"one", "two", "three"}; // initialized vector

    // 2. Add elements
    numbers.push_back(10);   // add to end
    numbers.push_back(20);
    numbers.emplace_back(30); // construct in place

    // 3. Access elements
    cout << "numbers[0] = " << numbers[0] << "\n";   // direct index access
    cout << "numbers.at(1) = " << numbers.at(1) << "\n"; // bounds-checked
    cout << "first = " << numbers.front() << ", last = " << numbers.back() << "\n";

    // 4. Vector size and capacity
    cout << "size = " << numbers.size() << ", capacity = " << numbers.capacity() << "\n";
    cout << "empty? " << boolalpha << numbers.empty() << "\n";

    // 5. Reserve capacity if you know the size in advance
    numbers.reserve(10);
    cout << "reserved capacity = " << numbers.capacity() << "\n";

    // 6. Insert in the middle
    numbers.insert(numbers.begin() + 1, 15); // insert 15 at index 1
    cout << "after insert: ";
    for (int value : numbers) cout << value << " ";
    cout << "\n";

    // 7. Erase an element by iterator
    numbers.erase(numbers.begin() + 2); // remove the element at index 2
    cout << "after erase: ";
    for (int value : numbers) cout << value << " ";
    cout << "\n";

    // 8. Add more values and demonstrate algorithms
    numbers.push_back(40);
    numbers.push_back(10);
    numbers.push_back(25);
    cout << "before sort: ";
    for (int value : numbers) cout << value << " ";
    cout << "\n";

    sort(numbers.begin(), numbers.end()); // STL sort algorithm
    cout << "after sort: ";
    for (int value : numbers) cout << value << " ";
    cout << "\n";

    // 9. Search with STL algorithms
    auto it = find(numbers.begin(), numbers.end(), 25);
    if (it != numbers.end()) {
        cout << "found 25 at index " << distance(numbers.begin(), it) << "\n";
    }

    int count10 = count(numbers.begin(), numbers.end(), 10);
    cout << "count of 10 = " << count10 << "\n";

    // 10. Sum and min/max
    int sum = accumulate(numbers.begin(), numbers.end(), 0);
    cout << "sum = " << sum << "\n";
    auto minIt = min_element(numbers.begin(), numbers.end());
    auto maxIt = max_element(numbers.begin(), numbers.end());
    cout << "min = " << *minIt << ", max = " << *maxIt << "\n";

    // 11. Lower bound / upper bound on sorted vector
    auto lower = lower_bound(numbers.begin(), numbers.end(), 20);
    auto upper = upper_bound(numbers.begin(), numbers.end(), 20);
    if (lower != numbers.end()) cout << "lower bound for 20 = " << *lower << "\n";
    if (upper != numbers.end()) cout << "upper bound for 20 = " << *upper << "\n";

    // 12. Remove all matching values (erase-remove idiom)
    numbers.erase(remove(numbers.begin(), numbers.end(), 10), numbers.end());
    cout << "after remove all 10s: ";
    for (int value : numbers) cout << value << " ";
    cout << "\n";

    // 13. Use vector of pairs and iterate with structured binding
    vector<pair<string, int>> grades = {
        {"Alice", 90},
        {"Bob", 85},
        {"Carol", 95}
    };

    cout << "grades:\n";
    for (const auto& [name, score] : grades) {
        std::cout << "  " << name << " -> " << score << "\n";
    }

    // 14. Clear all elements and shrink to fit
    numbers.clear();
    cout << "after clear, size = " << numbers.size() << ", empty = " << numbers.empty() << "\n";
    numbers.shrink_to_fit();
    cout << "capacity after shrink_to_fit = " << numbers.capacity() << "\n";

    return 0;
}
