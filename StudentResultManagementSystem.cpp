#include <bits/stdc++.h>
using namespace std;

struct Student {
    int roll;
    string name;
    int marks;

    Student() {}
    Student(int r, string n, int m) : roll(r), name(n), marks(m) {}
};

class HashTable {
private:
    vector<vector<Student>> table;
    int size;

    int hashFunction(int roll) { return roll % size; }

public:
    HashTable(int s = 10) : size(s) {
        table.resize(size);
    }

    void insert(Student s) {
        int index = hashFunction(s.roll);
        table[index].push_back(s);
    }

    Student* search(int roll) {
        int index = hashFunction(roll);
        for (auto &s : table[index])
            if (s.roll == roll)
                return &s;
        return nullptr;
    }

    void display() {
        cout << "\n--- Hash Table Contents ---\n";
        for (int i = 0; i < size; i++) {
            cout << "Bucket " << i << ": ";
            for (auto &s : table[i])
                cout << "[Roll:" << s.roll << ", Name:" << s.name 
                     << ", Marks:" << s.marks << "] ";
            cout << "\n";
        }
    }
};

Student* sequentialSearch(vector<Student> &arr, int roll) {
    for (auto &s : arr)
        if (s.roll == roll) return &s;
    return nullptr;
}

Student* binarySearch(vector<Student> &arr, int roll) {
    int low = 0, high = arr.size() - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (arr[mid].roll == roll) return &arr[mid];
        else if (roll < arr[mid].roll) high = mid - 1;
        else low = mid + 1;
    }
    return nullptr;
}

void heapify(vector<Student> &arr, int n, int i) {
    int largest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    if (left < n && arr[left].marks > arr[largest].marks)
        largest = left;

    if (right < n && arr[right].marks > arr[largest].marks)
        largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<Student> &arr) {
    int n = arr.size();

    for (int i = n/2 - 1; i >= 0; i--) 
        heapify(arr, n, i);

    for (int i = n-1; i >= 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

int partitionMarks(vector<Student> &arr, int low, int high) {
    int pivot = arr[high].marks;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j].marks < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i+1], arr[high]);
    return i + 1;
}

void quickSort(vector<Student> &arr, int low, int high) {
    if (low < high) {
        int p = partitionMarks(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

int getMaxRoll(vector<int> &arr) {
    return *max_element(arr.begin(), arr.end());
}

void countingSort(vector<int> &arr, int exp) {
    vector<int> output(arr.size());
    int count[10] = {0};

    for (int r : arr) count[(r / exp) % 10]++;

    for (int i = 1; i < 10; i++) count[i] += count[i - 1];

    for (int i = arr.size() - 1; i >= 0; i--) {
        int index = (arr[i] / exp) % 10;
        output[count[index] - 1] = arr[i];
        count[index]--;
    }

    arr = output;
}

void radixSort(vector<int> &arr) {
    int maxNum = getMaxRoll(arr);

    for (int exp = 1; maxNum / exp > 0; exp *= 10)
        countingSort(arr, exp);
}


long long measureHeapSort(vector<Student> arr) {
    auto start = chrono::high_resolution_clock::now();
    heapSort(arr);
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration_cast<chrono::microseconds>(end - start).count();
}

long long measureQuickSort(vector<Student> arr) {
    auto start = chrono::high_resolution_clock::now();
    quickSort(arr, 0, arr.size() - 1);
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration_cast<chrono::microseconds>(end - start).count();
}

int main() {
    vector<Student> students;
    HashTable ht(10);

    while (true) {
        cout << "\n======== Student Result Management System ========\n";
        cout << "1. Add Student\n";
        cout << "2. Sequential Search\n";
        cout << "3. Binary Search\n";
        cout << "4. Heap Sort by Marks\n";
        cout << "5. Quick Sort by Marks\n";
        cout << "6. Radix Sort Roll Numbers\n";
        cout << "7. Compare Sorting Algorithms\n";
        cout << "8. Display Hash Table\n";
        cout << "9. Exit\n";

        int ch;
        cout << "Enter choice: ";
        cin >> ch;

        if (ch == 1) {
            int roll, marks;
            string name;

            cout << "Roll: ";
            cin >> roll;
            cout << "Name: ";
            cin >> name;
            cout << "Marks: ";
            cin >> marks;

            Student s(roll, name, marks);
            students.push_back(s);
            ht.insert(s);

            cout << "Student Added Successfully!\n";
        }

        else if (ch == 2) {
            int roll;
            cout << "Enter roll: ";
            cin >> roll;

            Student* s = sequentialSearch(students, roll);
            if (s) cout << "Found: " << s->name << " | Marks: " << s->marks << "\n";
            else cout << "Not found!\n";
        }

        else if (ch == 3) {
            int roll;
            cout << "Enter roll: ";
            cin >> roll;

            sort(students.begin(), students.end(), [](Student &a, Student &b){
                return a.roll < b.roll;
            });

            Student* s = binarySearch(students, roll);
            if (s) cout << "Found: " << s->name << " | Marks: " << s->marks << "\n";
            else cout << "Not found!\n";
        }

        else if (ch == 4) {
            heapSort(students);
            cout << "Sorted by Marks (Heap Sort).\n";
        }

        else if (ch == 5) {
            quickSort(students, 0, students.size() - 1);
            cout << "Sorted by Marks (Quick Sort).\n";
        }

        else if (ch == 6) {
            vector<int> rolls;
            for (auto &s : students) rolls.push_back(s.roll);

            radixSort(rolls);

            cout << "Roll Numbers After Radix Sort:\n";
            for (int r : rolls) cout << r << " ";
            cout << "\n";
        }

        else if (ch == 7) {
            vector<Student> temp = students;

            long long t1 = measureHeapSort(temp);
            long long t2 = measureQuickSort(temp);

            cout << "\nPerformance Comparison (microseconds):\n";
            cout << "Heap Sort:  " << t1 << " us\n";
            cout << "Quick Sort: " << t2 << " us\n";
        }

        else if (ch == 8) {
            ht.display();
        }

        else if (ch == 9) {
            cout << "Exiting...\n";
            break;
        }

        else {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}
