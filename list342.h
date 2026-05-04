#ifndef LIST342_H_
#define LIST342_H_

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

template <class T>
class List342;

template <class T>
ostream& operator<<(ostream& out, const List342<T>& list);

template <class T>
class List342 {
    private:
        struct Node {
            T* data;
            Node* next;
        };
        Node* head;

    public:

        List342();
        List342(const List342<T>& other);
        ~List342();


        bool BuildList(string file_name);
        bool Insert( T* obj );
        bool Remove(T target, T& result);
        bool Peek(T target, T& result) const;
        int Size() const;
        void DeleteList();
        bool Merge(List342& list1);

        List342<T> operator+(const List342& list1) const;
        List342<T>& operator+=(const List342<T>& other);
        List342<T>& operator=(const List342<T>& other);
        bool operator==(const List342<T>& other) const;
        bool operator!=(const List342<T>& other) const;
        template <class U>
        friend ostream& operator<<(ostream& out, const List342<U>& list);
        

};

template <class T>
List342<T>::List342() : head(nullptr) {}

template <class T>
List342<T>::~List342() {
    DeleteList();
}

template <class T>
void List342<T>::DeleteList() {

    while (head != nullptr) {
        Node* temp = head;
        head = head->next;    
        delete temp->data;    
        delete temp;          
    }
}

template <class T>
bool List342<T>::Insert( T* obj) {

    Node* temp = head;

        // check for duplication
        while (temp != nullptr) {
            if (*temp->data == *obj){
                return false;
            }
            temp = temp->next;
        }
        
    Node* newNode =  new Node;
    newNode->data = new T(*obj);

    if (head==nullptr){
        newNode->next = nullptr;  
        head = newNode;
        return true;
    }

    if (*obj < *head->data) {
        newNode->next = head;
        head = newNode;
        return true;
    }

    // Find insertion point in sorted list
    temp = head;
    while (temp->next!=nullptr && *temp->next->data < *obj){
        temp = temp->next;
    }
    newNode->next = temp->next;
    temp->next = newNode;
    return true;
}

template <class T>
int List342<T>::Size() const{

    int count = 0;
    Node* temp = head;

    while (temp!=nullptr){
        count++;
        temp = temp->next;
    }
    return count;

}

template <class T>
bool List342<T>::Remove(T target, T& result) {
    
    if (head == nullptr) {
        return false;
    }

    if (*head->data == target) {
        result = *head->data;
        Node* temp = head;
        head = head->next;
        delete temp->data;
        delete temp;
        return true;
    }

    Node* current = head;
    while(current->next!=nullptr ) {
        if (*current->next->data == target) {
            result = *current->next->data;
            Node* temp = current->next;
            current->next = current->next->next;
            delete temp->data;
            delete temp;
            return true;

        }

        current = current->next;
    }
    return false;
}

template <class T>
bool List342<T>::Peek(T target, T& result) const {
    
    Node* current = head;
    while (current != nullptr) {      
        if (*current->data == target) {
            result = *current->data;
            return true;
        }
        current = current->next;
    }
    return false;  
}

template <class T>
bool List342<T>::Merge(List342& list1) {

     if (this == &list1) {
        return false;
    }

    // if list 1 is empty then it is already merged
    if (list1.head== nullptr) {
        return true;
    }

    // if the original list is empty then list1 becomes our original list
    if(head==nullptr) {
        head = list1.head;
        list1.head = nullptr;
        return true;
    }
    
    Node* current = head;
    Node* other = list1.head;
    Node* prev = nullptr;

    while (other != nullptr) {

        // Save next before deleting or moving
        Node* nextOther = other->next;  

        current = head;
        prev = nullptr;
        
        while (current != nullptr && *current->data < *other->data) {
            prev = current;
            current = current->next;
        }
        
        // Check duplicate
        if (current != nullptr && *current->data == *other->data) {
            delete other->data;
            delete other;
            other = nextOther;
            continue;
        }
        
        if (prev == nullptr) { 
            other->next = head;
            head = other;
        }
        else { 
            other->next = prev->next;
            prev->next = other;
        }
        
        other = nextOther;
    }
    
    list1.head = nullptr;
    return true;
}

template <class T>
bool List342<T>::BuildList(string file_name) {

    ifstream file(file_name);
    
    if (!file) {
        return false;
    }

    //need to overload input
    T temp;
    while (file >> temp) { 
        Insert(&temp);
    }
    
    file.close();
    return true;
}

template <class T>
ostream& operator<<(ostream& out, const List342<T>& list) {

    typename List342<T>::Node* current = list.head;
    while (current != nullptr) {
        out << *current->data;
        current = current->next;
    }
    
    return out;
}

template <class T>
List342<T>::List342(const List342<T>& other) {

    // Deep copy first node
    head = nullptr;
    
    if (other.head == nullptr) {
        return;
    }
    
    head = new Node;
    head->data = new T(*other.head->data);
    
    Node* current = head;
    Node* otherCurrent = other.head->next;
    
    // Deep copy remaining nodes
    while (otherCurrent != nullptr) {
        current->next = new Node;
        current = current->next;
        current->data = new T(*otherCurrent->data);
        otherCurrent = otherCurrent->next;
    }
    
    current->next = nullptr;
}

template <class T>
List342<T>& List342<T>::operator=(const List342<T>& other) {
    if (this == &other) {
        return *this;
    }
    
    DeleteList();
    
    if (other.head == nullptr) {
        head = nullptr;
        return *this;
    }
    
    head = new Node;
    head->data = new T(*other.head->data);
    
    Node* current = head;
    Node* otherCurrent = other.head->next;
    
    while (otherCurrent != nullptr) {
        current->next = new Node;
        current = current->next;
        current->data = new T(*otherCurrent->data);
        otherCurrent = otherCurrent->next;
    }
    
    current->next = nullptr;
    
    return *this;
}


template <class T>
bool List342<T>::operator==(const List342<T>& other) const {

    Node* current1 = head;
    Node* current2 = other.head;

    while(current1!=nullptr && current2!=nullptr){
        if(*current1->data != *current2->data){
            return false;
        }
        current1 = current1->next;
        current2 = current2->next;

    }

    // bool should be true if both list are same size already checked if data is same
    bool check_if_null = (current1 == nullptr && current2 == nullptr);

    return check_if_null;
    
}

template <class T>
bool List342<T>::operator!=(const List342<T>& other) const {
    return !(*this==other);
}

template <class T>
List342<T>& List342<T>::operator+=(const List342<T>& other){
    // Make a copy since Merge empties the source list
    List342<T> temp_copy(other);
    
    // Merge handles duplicates and keeps the order sorted
    Merge(temp_copy);
    
    return *this;
}

template <class T>
List342<T> List342<T>::operator+(const List342<T>& other) const {

    List342<T> result = *this;
    result += other;
    return result;
}

#endif

