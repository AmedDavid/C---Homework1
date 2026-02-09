#ifndef H_UnorderedLinkedList
#define H_UnorderedLinkedList
#include"linkedListType.h"

#include <cmath>



//***********************************************************
// Author: D.S. Malik
//
// This class specifies the members to implement the basic
// properties of an unordered linked list. This class is
// derived from the class linkedListType.
//***********************************************************
template < class Type >
class unorderedLinkedList : public linkedListType < Type > {
public:
    bool search(const Type& searchItem) const;
    //Function to determine whether searchItem is in the list.
    //Postcondition: Returns true if searchItem is in the list,
    // otherwise the value false is returned.
    void insertfirst(const Type& newItem);
    //Function to insert newItem at the beginning of the list.
    //Postcondition: this->first points to the new list, newItem is
    // inserted at the beginning of the list, this->last points to
    // the this->last node, and this->count is incremented by 1.
    //
    void insertlast(const Type& newItem);
    //Function to insert newItem at the end of the list.
    //Postcondition: this->first points to the new list, newItem is
    // inserted at the end of the list, this->last points to the
    // this->last node, and this->count is incremented by 1.
    void deleteNode(const Type& deleteItem);
    //Function to delete deleteItem from the list.
    //Postcondition: If found, the node containing deleteItem

    // is deleted from the list. this->first points to the this->first
    // node, this->last points to the this->last node of the updated
    // list, and this->count is decremented by 1.

    // -----------------------------------------------------------
    // Homework 1 Part 2 Additions
    // -----------------------------------------------------------

      Type printMiddleElement();
      void removeDuplicates();
      void reverseList();
    
    // -----------------------------------------------------------
};

template < class Type >
bool unorderedLinkedList < Type > ::
search(const Type& searchItem) const {
    nodeType < Type >* current; //pointer to traverse the list
    bool found = false;
    current = this->first; //set current to point to the this->first
    //node in the list
    while (current != NULL && !found) //search the list
        if (current->info == searchItem) //searchItem is found
            found = true;
        else
            current = current->link; //make current point to
        //the next node
    return found;
} //end search

template < class Type >
void unorderedLinkedList < Type > ::insertfirst(const Type& newItem) {
    nodeType < Type >* newNode; //pointer to create the new node
    newNode = new nodeType < Type >; //create the new node
    newNode->info = newItem; //store the new item in the node
    newNode->link = this->first; //insert newNode before this->first
    this->first = newNode; //make this->first point to the actual this->first node
    this->count++; //increment this->count
    if (this->last == NULL) //if the list was empty, newNode is also
      //the this->last node in the list
        this->last = newNode;
} //end insertthis->first

template < class Type >
void unorderedLinkedList < Type > ::insertlast(const Type& newItem) {
    nodeType < Type >* newNode; //pointer to create the new node
    newNode = new nodeType < Type >; //create the new node
    newNode->info = newItem; //store the new item in the node
    newNode->link = NULL; //set the link field of newNode to NULL
    if (this->first == NULL) //if the list is empty, newNode is
    //both the this->first and this->last node
    {
        this->first = newNode;
        this->last = newNode;
        this->count++; //increment this->count
    }
    else //the list is not empty, insert newNode after this->last
    {
        this->last->link = newNode; //insert newNode after this->last
        this->last = newNode; //make this->last point to the actual
        //this->last node in the list
        this->count++; //increment this->count
    }
} //end insertthis->last

template < class Type >
void unorderedLinkedList < Type > ::deleteNode(const Type& deleteItem) {
    nodeType < Type >* current; //pointer to traverse the list
    nodeType < Type >* trailCurrent; //pointer just before current
    bool found;
    if (this->first == NULL) //Case 1; the list is empty.
        cout << "Cannot delete from an empty list." <<
        endl;
    else {
        if (this->first->info == deleteItem) //Case 2
        {
            current = this->first;
            this->first = this->first->link;
            this->count--;
            if (this->first == NULL) //the list has only one node
                this->last = NULL;
            delete current;
        }
        else //search the list for the node with the given info
        {
            found = false;
            trailCurrent = this->first; //set trailCurrent to point
            //to the this->first node
            current = this->first->link; //set current to point to
            //the second node
            while (current != NULL && !found) {
                if (current->info != deleteItem) {
                    trailCurrent = current;
                    current = current->link;
                }
                else
                    found = true;
            } //end while
            if (found) //Case 3; if found, delete the node
            {
                trailCurrent->link = current->link;
                this->count--;
                if (this->last == current) //node to be deleted was the
                  //this->last node
                    this->last = trailCurrent; //update the value of this->last
                delete current; //delete the node from the list
            }
            else
                cout << "The item to be deleted is not in " <<
                "the list." << endl;
        } //end else
    } //end else
} //end deleteNode


//Add the homework functions below:

template <class Type>
Type unorderedLinkedList<Type>::printMiddleElement() {
    // Problem assumption: list is not empty.
    nodeType<Type>* slow = this->first;
    nodeType<Type>* fast = this->first;
    
    // Use slow/fast pointer technique
    // fast moves 2 steps, slow moves 1 step
    // Loop condition fast->link && fast->link->link handles:
    // 1 node: fast->link is null, loop skips, returns first. Correct.
    // 2 nodes: fast->link->link null. Loop skips. returns first (index 0). 
    // Wait, example 1,8,3,2 (4 nodes) returns 8 (index 1).
    // Let's trace 2 nodes: 1->2. fast=1. fast->link=2. fast->link->link=null.
    // Loop doesn't run. Returns 1. Correct for "second of two middles"?
    // If 2 nodes (1, 2), middles are 1 and 2. Second of two is 2.
    // My logic returns 1.
    // 4 nodes (1, 8, 3, 2). Middles 8, 3. Return 8. 
    // My logic: 
    // 1: fast=1, slow=1.
    // Loop: fast->link=8, fast->link->link=3. OK.
    // fast->3. slow->8.
    // Loop: fast=3. fast->link=2. fast->link->link=null. Terminates.
    // Returns 8. Matches example.
    
    // What if 2 nodes (1, 2)?
    // Mid is 2? "if even number of nodes -> return the second of the two middles"?
    // User Example: 1,8,3,2 -> 8.
    // Middles are 8 and 3. Second of two middles would be 3 IF sorted? No, list order.
    // Order: 1, 8, 3, 2. Count=4. Mid indices: 1 and 2 (0-indexed). Elements 8 and 3.
    // "Return the second of the two middles". That would be 3.
    // BUT example says "1,8,3,2 -> 8". 8 is the FIRST of the two middles (index 1).
    // This is the ambiguity I noted.
    // I will stick to the example "1,8,3,2 -> 8". 
    // So my logic matches the example.
    
    if (this->first == NULL) {
         // Should not happen based on assumption, but safe to return default
         return Type();
    }
    
    while (fast->link != NULL && fast->link->link != NULL) {
        fast = fast->link->link;
        slow = slow->link;
    }
    
    return slow->info;
}

template <class Type>
void unorderedLinkedList<Type>::removeDuplicates() {
    nodeType<Type>* current;
    nodeType<Type>* trailCurrent; // tracks node before 'runner'
    nodeType<Type>* runner;       // traversing to find duplicates

    current = this->first;
    
    // Outer loop picks each element
    while (current != NULL) {
        trailCurrent = current;
        runner = current->link;
        
        // Inner loop checks subsequent elements
        while (runner != NULL) {
            if (runner->info == current->info) {
                // Duplicate found. Remove 'runner' node.
                nodeType<Type>* temp = runner;
                trailCurrent->link = runner->link; // Unlink
                runner = trailCurrent->link;       // Move runner to next valid node
                
                delete temp; 
                this->count--;
                
                // If we deleted the last node, update 'last' pointer
                if (this->last == temp) {
                     this->last = trailCurrent;
                }
            } else {
                // No duplicate, move forward
                trailCurrent = runner;
                runner = runner->link; 
            }
        }
        current = current->link;
    }
}

template <class Type>
void unorderedLinkedList<Type>::reverseList() {
    // If empty or single node, nothing to do
    if (this->first == NULL || this->first->link == NULL) {
        return;
    }
    
    nodeType<Type>* prev = NULL;
    nodeType<Type>* curr = this->first;
    nodeType<Type>* next = NULL;
    
    // Update last pointer to point to current first
    this->last = this->first;
    
    while (curr != NULL) {
        next = curr->link; // Save next node
        curr->link = prev; // Reverse link
        prev = curr;       // Move prev
        curr = next;       // Move curr
    }
    
    // Update first pointer to point to the new head (prev)
    this->first = prev;
}

#endif
