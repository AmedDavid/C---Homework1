#include <iostream> 
#include <cassert>
#include "unorderedLinkedList.h" 
using namespace std; 
int main() 
{
    unorderedLinkedList<int>L;
    int mid;

    L.initializeList();
    L.insertlast(1);
    L.insertlast(3);
    L.insertlast(2);
    L.insertlast(5);
    L.insertlast(6);
    L.insertlast(2);
    L.insertlast(11);
    
    cout<<endl;
    cout<<"List L: ";
    L.print();
    
    cout<<"\n---------------------------------- "<<endl;
    mid = L.printMiddleElement();
    cout<<"The middle element of the list L is "<<mid<<endl;
    
    cout << "\n---------------------------------- "<<endl;
    L.removeDuplicates();
    cout<<"List L after removing duplicates: ";
    L.print();
    
    cout<<"\n---------------------------------- "<<endl;
    L.reverseList();
    cout << "List L after being reversed: ";
    L.print();
   

    return 0;
}
