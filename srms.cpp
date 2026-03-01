#include <iostream>
#include <string>
using namespace std;

struct Student {
    int id;
    string name;
    float gpa;
    Student *left, *right;
};

class StudentBST {
private:
    Student* root;

    Student* createNode(int id, string name, float gpa) {
        Student* s = new Student();
        s->id = id;
        s->name = name;
        s->gpa = gpa;
        s->left = s->right = NULL;
        return s;
    }

    Student* insert(Student* node, int id, string name, float gpa) {
        if (node == NULL)
            return createNode(id, name, gpa);

        if (id < node->id)
            node->left = insert(node->left, id, name, gpa);
        else if (id > node->id)
            node->right = insert(node->right, id, name, gpa);

        return node;
    }

    Student* search(Student* node, int id) {
        if (node == NULL || node->id == id)
            return node;
        if (id < node->id)
            return search(node->left, id);
        return search(node->right, id);
    }

    Student* findMin(Student* node) {
        while (node && node->left != NULL)
            node = node->left;
        return node;
    }

    Student* deleteNode(Student* node, int id) {
        if (node == NULL) return node;

        if (id < node->id)
            node->left = deleteNode(node->left, id);
        else if (id > node->id)
            node->right = deleteNode(node->right, id);
        else {
            if (node->left == NULL) {
                Student* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == NULL) {
                Student* temp = node->left;
                delete node;
                return temp;
            }
            Student* temp = findMin(node->right);
            node->id = temp->id;
            node->name = temp->name;
            node->gpa = temp->gpa;
            node->right = deleteNode(node->right, temp->id);
        }
        return node;
    }

    void listByGPA(Student* node, float min, float max) {
        if (node == NULL) return;
        listByGPA(node->left, min, max);
        if (node->gpa >= min && node->gpa <= max)
            cout << node->id << " | " << node->name << " | GPA: " << node->gpa << endl;
        listByGPA(node->right, min, max);
    }

public:
    StudentBST() {
        root = NULL;
    }

    void addStudent(int id, string name, float gpa) {
        root = insert(root, id, name, gpa);
        cout << "Student added.\n";
    }

    void findStudent(int id) {
        Student* s = search(root, id);
        if (s)
            cout << "Found: " << s->name << " | GPA: " << s->gpa << endl;
        else
            cout << "Student not found.\n";
    }

    void updateGPA(int id, float gpa) {
        Student* s = search(root, id);
        if (s) {
            s->gpa = gpa;
            cout << "GPA updated.\n";
        } else {
            cout << "Student not found.\n";
        }
    }

    void removeStudent(int id) {
        root = deleteNode(root, id);
        cout << "Student removed if existed.\n";
    }

    void listStudentsByGPA(float min, float max) {
        cout << "Students with GPA in range:\n";
        listByGPA(root, min, max);
    }
};

int main() {
    StudentBST bst;
    int choice;

    do {
        cout << "\n1.Add Student\n2.Search Student\n3.Update GPA\n4.List by GPA Range\n5.Remove Student\n0.Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            int id;
            string name;
            float gpa;
            cout << "ID Name GPA: ";
            cin >> id >> name >> gpa;
            bst.addStudent(id, name, gpa);
        }
        else if (choice == 2) {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            bst.findStudent(id);
        }
        else if (choice == 3) {
            int id;
            float gpa;
            cout << "ID NewGPA: ";
            cin >> id >> gpa;
            bst.updateGPA(id, gpa);
        }
        else if (choice == 4) {
            float min, max;
            cout << "Min GPA Max GPA: ";
            cin >> min >> max;
            bst.listStudentsByGPA(min, max);
        }
        else if (choice == 5) {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            bst.removeStudent(id);
        }

    } while (choice != 0);

    return 0;
}
