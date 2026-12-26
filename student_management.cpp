#include <iostream>
#include <string>
using namespace std;

struct Student {
    int id;
    string name;
    int age;
    string department;
    float gpa;
    Student* prev;
    Student* next;
};

int readNumber(string msg) {
    int x;
    cout << msg;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a number: ";
    }
    return x;
}

float readGPA() {
    float g;
    cout << "Enter GPA: ";
    while (!(cin >> g) || g < 0 || g > 4) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter GPA from 0 to 4: ";
    }
    return g;
}

string readText(string msg) {
    string t;
    cout << msg;
    getline(cin >> ws, t);
    return t;
}

Student* createStudent(int id) {
    Student* s = new Student;
    s->id = id;
    s->name = readText("Enter Name: ");
    s->age = readNumber("Enter Age: ");
    s->department = readText("Enter Department: ");
    s->gpa = readGPA();
    s->prev = NULL;
    s->next = NULL;
    return s;
}

void show(Student* s) {
    cout << s->id << " | " << s->name << " | " << s->age << " | "
         << s->department << " | " << s->gpa << endl;
}

class DoublyLinkedList {
public:
    Student* head = NULL;
    Student* tail = NULL;

    Student* search(int id) {
        Student* temp = head;
        while (temp != NULL && temp->id != id)
            temp = temp->next;
        return temp;
    }

    int count() {
        int c = 0;
        for (Student* temp = head; temp != NULL; temp = temp->next)
            c++;
        return c;
    }

    void addBeginning(Student* s) {
        s->prev = NULL;
        s->next = head;
        if (head == NULL)
            tail = s;
        else
            head->prev = s;
        head = s;
    }

    void addEnd(Student* s) {
        s->next = NULL;
        s->prev = tail;
        if (tail == NULL)
            head = s;
        else
            tail->next = s;
        tail = s;
    }

    void addPosition(Student* s, int pos) {
        if (pos == 1)
            addBeginning(s);
        else if (pos == count() + 1)
            addEnd(s);
        else {
            Student* temp = head;
            for (int i = 1; i < pos; i++)
                temp = temp->next;
            s->next = temp;
            s->prev = temp->prev;
            temp->prev->next = s;
            temp->prev = s;
        }
    }

    void remove(Student* s) {
        if (s == head)
            head = s->next;
        else
            s->prev->next = s->next;
        if (s == tail)
            tail = s->prev;
        else
            s->next->prev = s->prev;
    }

    void displayForward() {
        for (Student* temp = head; temp != NULL; temp = temp->next)
            show(temp);
        cout << "HEAD -> ";
        for (Student* temp = head; temp != NULL; temp = temp->next)
            cout << temp->id << " -> ";
        cout << "NULL" << endl;
    }

    void displayBackward() {
        for (Student* temp = tail; temp != NULL; temp = temp->prev)
            show(temp);
        cout << "NULL <- ";
        for (Student* temp = head; temp != NULL; temp = temp->next)
            cout << temp->id << " <- ";
        cout << "TAIL" << endl;
    }

    void reverse() {
        Student* temp = head;
        while (temp != NULL) {
            swap(temp->prev, temp->next);
            temp = temp->prev;
        }
        swap(head, tail);
    }

    void sortByGPA() {
        for (Student* i = head; i != NULL; i = i->next) {
            for (Student* j = i->next; j != NULL; j = j->next) {
                if (j->gpa > i->gpa) {
                    swap(i->id, j->id);
                    swap(i->name, j->name);
                    swap(i->age, j->age);
                    swap(i->department, j->department);
                    swap(i->gpa, j->gpa);
                }
            }
        }
    }

    ~DoublyLinkedList() {
        while (head != NULL) {
            Student* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

class Stack {
public:
    Student* top = NULL;

    void push(Student* s) {
        s->next = top;
        top = s;
    }

    Student* pop() {
        Student* s = top;
        top = top->next;
        return s;
    }

    void display() {
        if (top == NULL) {
            cout << "Stack is empty (underflow)" << endl;
            return;
        }
        for (Student* temp = top; temp != NULL; temp = temp->next)
            show(temp);
        cout << "TOP -> ";
        for (Student* temp = top; temp != NULL; temp = temp->next)
            cout << temp->id << " -> ";
        cout << "NULL" << endl;
    }

    ~Stack() {
        while (top != NULL)
            delete pop();
    }
};

class Queue {
public:
    Student* front = NULL;
    Student* rear = NULL;
    int total = 0;

    bool exists(int id) {
        for (Student* temp = front; temp != NULL; temp = temp->next)
            if (temp->id == id)
                return true;
        return false;
    }

    void enqueue(Student* s) {
        if (rear == NULL)
            front = s;
        else
            rear->next = s;
        rear = s;
        total++;
    }

    Student* dequeue() {
        Student* s = front;
        front = front->next;
        if (front == NULL)
            rear = NULL;
        total--;
        return s;
    }

    void display() {
        if (front == NULL) {
            cout << "Queue is empty" << endl;
            return;
        }
        for (Student* temp = front; temp != NULL; temp = temp->next)
            show(temp);
        cout << "FRONT -> ";
        for (Student* temp = front; temp != rear; temp = temp->next)
            cout << temp->id << " -> ";
        cout << rear->id << " <- REAR" << endl;
        cout << "Waiting: " << total << endl;
    }

    ~Queue() {
        while (front != NULL)
            delete dequeue();
    }
};

int main() {
    DoublyLinkedList list;
    Stack st;
    Queue q;
    int choice;

    do {
        cout << "\n=========================================\n";
        cout << "        STUDENT RECORD MANAGEMENT\n";
        cout << "=========================================\n";
        cout << "1. Add Student at Beginning\n";
        cout << "2. Add Student at End\n";
        cout << "3. Add Student at Specific Position\n";
        cout << "4. Delete First Student\n";
        cout << "5. Delete Last Student\n";
        cout << "6. Delete Student by ID\n";
        cout << "7. Search Student by ID\n";
        cout << "8. Update Student Record\n";
        cout << "9. Display Records (Forward)\n";
        cout << "10. Display Records (Backward)\n";
        cout << "11. Count Total Students\n";
        cout << "12. Reverse Doubly Linked List\n";
        cout << "13. Undo Last Delete (Stack)\n";
        cout << "14. View Deleted Records (Stack)\n";
        cout << "15. Add Applicant to Admission Queue\n";
        cout << "16. Admit Next Applicant (Dequeue)\n";
        cout << "17. View Admission Queue\n";
        cout << "18. Exit\n";
        cout << "19. Sort by GPA\n";
        choice = readNumber("Enter Your Choice: ");

        if (choice >= 1 && choice <= 3) {
            int id = readNumber("Enter ID: ");
            if (list.search(id) != NULL)
                cout << "ID already exists" << endl;
            else if (choice == 1)
                list.addBeginning(createStudent(id));
            else if (choice == 2)
                list.addEnd(createStudent(id));
            else {
                int pos = readNumber("Enter Position: ");
                if (pos < 1 || pos > list.count() + 1)
                    cout << "Invalid position" << endl;
                else
                    list.addPosition(createStudent(id), pos);
            }
        }
        else if (choice >= 4 && choice <= 6) {
            Student* s = list.head;
            if (choice == 5)
                s = list.tail;
            if (choice == 6)
                s = list.search(readNumber("Enter ID: "));
            if (s == NULL && list.head == NULL)
                cout << "List is empty" << endl;
            else if (s == NULL)
                cout << "Student not found" << endl;
            else {
                list.remove(s);
                st.push(s);
                cout << "Deleted " << s->id << endl;
            }
        }
        else if (choice == 7 || choice == 8) {
            Student* s = list.search(readNumber("Enter ID: "));
            if (s == NULL)
                cout << "Student not found" << endl;
            else if (choice == 7)
                show(s);
            else {
                int field = readNumber("1.Name 2.Age 3.Department 4.GPA: ");
                if (field == 1)
                    s->name = readText("New Name: ");
                else if (field == 2)
                    s->age = readNumber("New Age: ");
                else if (field == 3)
                    s->department = readText("New Department: ");
                else if (field == 4)
                    s->gpa = readGPA();
                else
                    cout << "Invalid field" << endl;
            }
        }
        else if (choice == 9)
            list.displayForward();
        else if (choice == 10)
            list.displayBackward();
        else if (choice == 11) {
            cout << "Total students: " << list.count() << endl;
            if (list.head != NULL) {
                cout << "First: ";
                show(list.head);
                cout << "Last: ";
                show(list.tail);
            }
        }
        else if (choice == 12) {
            list.reverse();
            cout << "List reversed" << endl;
        }
        else if (choice == 13) {
            if (st.top == NULL)
                cout << "Stack is empty (underflow)" << endl;
            else if (list.search(st.top->id) != NULL)
                cout << "Undo refused, ID already exists" << endl;
            else {
                list.addEnd(st.pop());
                cout << "Student restored" << endl;
            }
        }
        else if (choice == 14)
            st.display();
        else if (choice == 15) {
            int id = readNumber("Enter ID: ");
            if (list.search(id) != NULL || q.exists(id))
                cout << "ID already exists" << endl;
            else
                q.enqueue(createStudent(id));
        }
        else if (choice == 16) {
            if (q.front == NULL)
                cout << "Queue is empty" << endl;
            else {
                Student* s = q.dequeue();
                if (list.search(s->id) != NULL) {
                    cout << "Rejected, ID already exists" << endl;
                    delete s;
                }
                else {
                    list.addEnd(s);
                    cout << "Admitted " << s->id << endl;
                }
            }
        }
        else if (choice == 17)
            q.display();
        else if (choice == 19) {
            list.sortByGPA();
            cout << "Sorted by GPA" << endl;
        }
        else if (choice != 18)
            cout << "Invalid choice" << endl;

    } while (choice != 18 && !cin.eof());
}
