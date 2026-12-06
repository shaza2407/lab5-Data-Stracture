#include <iostream>
using namespace std;
//Dictionary using hash table
class Node {
public:
    string key;
    string value;
    Node* next;
    Node(string key , string value) {
        this->key = key;
        this->value = value;
        next = NULL;
    }
};

class HashTable {
    int size;
    Node ** table;
public:
    HashTable(int size) {
        this->size = size;
        table = new Node *[size];
        for (int i=0 ; i< size ; i++)
            table[i] = NULL;
    }

    int hashFun(string key) {
        unsigned long int hash =0;
        for (char c : key) {
            hash = hash*31+c;
        }
        return hash % size;
    }

    void insert(string key , string value) {
        //index
        int index = hashFun(key);

        Node *curr = table[index];
        while (curr != NULL) {
            //overwrite
            if (curr->key == key) {
                curr->value =value;
            }
            curr = curr->next;
        }
        Node *newNode = new Node(key , value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    string search(string key) {
        int indx = hashFun(key);
        Node* curr = table[indx];
        while (curr != NULL) {
            if (curr->key == key)
                return curr->value;
            curr = curr->next;
        }
        return "Not Found\n";
    }

    void display() {
        for (int i=0 ; i< size ; i++) {
            Node* curr =table[i];
            cout << "indx: " << i << " : ";
            while (curr!= NULL) {
                cout << curr->key << " : " << curr->value<< " | ";
                curr = curr->next;
            }
            cout << endl;
        }

    }
    ~HashTable() {
        for (int i=0 ; i<size ; i++) {
            Node*curr = table[i];
            while (curr !=NULL) {
                Node* t = curr;
                curr = curr->next;
                delete t;
            }
        }
        delete[] table;
    }
};
int main() {
    HashTable h(10);
    cout << h.hashFun("cat") << endl;
    cout << h.hashFun("tac") << endl;
    cout<< h.hashFun("act") << endl;
    cout << h.hashFun("abc") << endl;
    h.insert("name" ,"shaza");
    h.insert("age" ,"22");
    h.insert("city" ,"october");
    h.insert("gov" ,"giza");

    cout<< h.search("name") << endl;
    cout<< h.search("age") << endl;
    cout<< h.search("city") << endl;
    cout<< h.search("gov") << endl;



}