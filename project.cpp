#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int id;
    string name;
    int marks;
    Node* next;

    Node(int i, string n, int m) {
        id = i;
        name = n;
        marks = m;
        next = NULL;
    }
};

Node* head = NULL;

void addStudent() {
    int id, marks;
    string name;

    cout << "Enter ID: ";
    cin >> id;

    cout << "Enter Name: ";
    cin >> name;

    cout << "Enter Marks: ";
    cin >> marks;

    Node* newNode = new Node(id, name, marks);

    if (head == NULL) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }

    cout << "Student Added Successfully\n";
}

void displayStudents() {
    if (head == NULL) {
        cout << "No Records Found\n";
        return;
    }

    Node* temp = head;

    cout << "\nID\tName\tMarks\n";

    while (temp != NULL) {
        cout << temp->id << "\t" << temp->name << "\t" << temp->marks << endl;
        temp = temp->next;
    }
}

void deleteStudent() {
    int id;
    cout << "Enter ID to Delete: ";
    cin >> id;

    Node *temp = head, *prev = NULL;

    if (temp != NULL && temp->id == id) {
        head = temp->next;
        delete temp;
        cout << "Deleted Successfully\n";
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Student Not Found\n";
        return;
    }

    prev->next = temp->next;
    delete temp;

    cout << "Deleted Successfully\n";
}

vector<int> getMarks() {
    vector<int> arr;
    Node* temp = head;

    while (temp != NULL) {
        arr.push_back(temp->marks);
        temp = temp->next;
    }

    return arr;
}

void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;

        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);

        merge(arr, l, m, r);
    }
}

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int binarySearch(vector<int>& arr, int key) {
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (arr[mid] == key)
            return mid;

        if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Delete Student\n";
        cout << "4. Merge Sort Marks\n";
        cout << "5. Quick Sort Marks\n";
        cout << "6. Binary Search Marks\n";
        cout << "7. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addStudent();
            break;

        case 2:
            displayStudents();
            break;

        case 3:
            deleteStudent();
            break;

        case 4: {
            vector<int> arr = getMarks();

            mergeSort(arr, 0, arr.size() - 1);

            cout << "Marks After Merge Sort:\n";
            for (int x : arr)
                cout << x << " ";
            cout << endl;
            break;
        }

        case 5: {
            vector<int> arr = getMarks();

            quickSort(arr, 0, arr.size() - 1);

            cout << "Marks After Quick Sort:\n";
            for (int x : arr)
                cout << x << " ";
            cout << endl;
            break;
        }

        case 6: {
            vector<int> arr = getMarks();

            mergeSort(arr, 0, arr.size() - 1);

            int key;
            cout << "Enter Marks to Search: ";
            cin >> key;

            int result = binarySearch(arr, key);

            if (result != -1)
                cout << "Marks Found\n";
            else
                cout << "Marks Not Found\n";

            break;
        }

        case 7:
            cout << "Thank You\n";
            break;

        default:
            cout << "Invalid Choice\n";
        }

    } while (choice != 7);

    return 0;
}