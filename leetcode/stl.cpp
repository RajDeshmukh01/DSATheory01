#include <algorithm>
#include <array>
#include <bitset>
#include <deque>
#include <forward_list>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

void vectorFunctions() {
	vector<int> values{5, 2, 8, 2};
	values.push_back(10);
	values.emplace_back(12);
	values.insert(values.begin() + 1, 7);
	values.erase(values.begin() + 2);
	values.pop_back();
	values.resize(6, 0);
	values.reserve(20);

	sort(values.begin(), values.end());
	reverse(values.begin(), values.end());
	values.shrink_to_fit();
	cout << "vector: " << values.size() << ' ' << values.front() << ' '
    << values.back() << '\n';
}

void arrayAndStringFunctions() {
	array<int, 5> numbers{4, 1, 3, 2, 5};
	sort(numbers.begin(), numbers.end());
	cout << "array: " << numbers.at(0) << ' ' << numbers.size() << '\n';

	string text = "hello world";
	text.append("!");
	text.insert(0, "say ");
	text.replace(0, 3, "use");
	text.erase(text.find(' '), 1);
	cout << "string: " << text << ' ' << text.substr(0, 3) << ' '
		 << text.find("world") << '\n';
}

void pairTupleFunctions() {
	pair<string, int> person{"Ada", 36};
	auto record = make_tuple(7, string("C++"), 98.5);
	cout << "pair/tuple: " << person.first << ' ' << person.second << ' '
		 << get<1>(record) << ' ' << get<2>(record) << '\n';
}

void dequeListFunctions() {
	deque<int> line{2, 3};
	line.push_front(1);
	line.push_back(4);
	line.emplace_front(0);
	line.emplace_back(5);
	line.pop_front();
	line.pop_back();

	list<int> linked{3, 1, 2, 1};
	linked.sort();
	linked.unique();
	linked.remove(2);
	linked.push_front(0);
	linked.push_back(4);

	forward_list<int> singly{3, 2, 1};
	singly.sort();
	singly.push_front(0);
	singly.remove(2);
	cout << "deque/list: " << line.front() << ' ' << linked.size() << ' '
		 << singly.front() << '\n';
}

void adaptorFunctions() {
	stack<int> stackValues;
	stackValues.push(1);
	stackValues.emplace(2);
	cout << "stack: " << stackValues.top() << '\n';
	stackValues.pop();

	queue<int> queueValues;
	queueValues.push(1);
	queueValues.emplace(2);
	cout << "queue: " << queueValues.front() << ' ' << queueValues.back() << '\n';
	queueValues.pop();

	priority_queue<int> maxHeap{less<int>(), vector<int>{3, 1, 5}};
	priority_queue<int, vector<int>, greater<int>> minHeap;
	minHeap.push(3);
	minHeap.push(1);
	minHeap.push(5);
	cout << "priority_queue: " << maxHeap.top() << ' ' << minHeap.top() << '\n';
}

void orderedSetFunctions() {
	set<int> ordered{4, 1, 3, 1};
	ordered.insert(2);
	ordered.emplace(5);
	ordered.erase(4);
	cout << "set: " << ordered.count(3) << ' ' << *ordered.begin() << ' '
		 << *ordered.rbegin() << ' ' << ordered.lower_bound(3)->operator*() << '\n';

	multiset<int> repeated{2, 2, 3};
	repeated.insert(2);
	cout << "multiset: " << repeated.count(2) << '\n';
}

void mapFunctions() {
	map<string, int> scores{{"math", 90}, {"cpp", 95}};
	scores["dsa"] = 100;
	scores.emplace("english", 88);
	scores.insert_or_assign("cpp", 99);
	scores.erase("english");
	if (auto found = scores.find("dsa"); found != scores.end())
		cout << "map: " << found->first << ' ' << found->second << ' '
			 << scores.at("cpp") << '\n';

	multimap<int, string> groups{{1, "one"}, {1, "uno"}};
	cout << "multimap: " << groups.count(1) << '\n';
}

void unorderedFunctions() {
	unordered_set<int> unique{1, 2, 2, 3};
	unique.insert(4);
	unique.erase(1);

	unordered_map<string, int> frequency;
	for (const string& word : {"cpp", "stl", "cpp"})
		++frequency[word];
	cout << "unordered: " << unique.count(2) << ' ' << frequency["cpp"] << '\n';
}

void algorithmFunctions() {
	vector<int> values{1, 2, 2, 3, 4, 5};
	cout << boolalpha;
	cout << "search: " << binary_search(values.begin(), values.end(), 3) << ' '
		 << (lower_bound(values.begin(), values.end(), 2) - values.begin()) << ' '
		 << (upper_bound(values.begin(), values.end(), 2) - values.begin()) << '\n';

	auto [minimum, maximum] = minmax_element(values.begin(), values.end());
	cout << "minmax: " << *minimum << ' ' << *maximum << ' '
		 << count(values.begin(), values.end(), 2) << ' '
		 << count_if(values.begin(), values.end(), [](int value) { return value % 2 == 0; })
		 << '\n';

	vector<int> changed = values;
	transform(changed.begin(), changed.end(), changed.begin(), [](int value) {
		return value * value;
	});
	changed.erase(unique(changed.begin(), changed.end()), changed.end());
	remove(changed.begin(), changed.end(), 9);
	cout << "transform/unique/remove: " << changed.size() << '\n';
}

void numericFunctions() {
	vector<int> values{1, 2, 3, 4, 5};
	int sum = accumulate(values.begin(), values.end(), 0);
	int product = accumulate(values.begin(), values.end(), 1, multiplies<int>());
	vector<int> prefix(values.size());
	partial_sum(values.begin(), values.end(), prefix.begin());
	int inner = inner_product(values.begin(), values.end(), values.begin(), 0);
	iota(values.begin(), values.end(), 10);
	cout << "numeric: " << sum << ' ' << product << ' ' << prefix.back() << ' '
		 << inner << ' ' << values.front() << '\n';
}

void iteratorAndBitsetFunctions() {
	vector<int> values{1, 2, 3};
	cout << "iterator: " << *next(values.begin(), 1) << ' '
		 << *prev(values.end(), 1) << ' ' << distance(values.begin(), values.end()) << '\n';

	bitset<8> bits(string("10110000"));
	bits.set(0).reset(4).flip(1);
	cout << "bitset: " << bits << ' ' << bits.count() << ' ' << bits.test(0) << '\n';
}

int main() {
	vectorFunctions();
	arrayAndStringFunctions();
	pairTupleFunctions();
	dequeListFunctions();
	adaptorFunctions();
	orderedSetFunctions();
	mapFunctions();
	unorderedFunctions();
	algorithmFunctions();
	numericFunctions();
	iteratorAndBitsetFunctions();
}
