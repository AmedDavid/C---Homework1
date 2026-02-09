#include "arrayListType.h"
#include <iostream>


int main() 
{
    arrayListType<int> L1, L2;

    // Insert elements into the list
    L1.insertEnd(1);
    L1.insertEnd(2);
    L1.insertEnd(3);
    L1.insertEnd(2);
    L1.insertEnd(1);
    
    L2.insertEnd(3);
    L2.insertEnd(5);
    L2.insertEnd(1);
    L2.insertEnd(3);
    L2.insertEnd(1);

    // Display the original list
    cout<<"The original list#1 is: ";
    L1.print();
    cout<<"The original list#2 is: ";
    L2.print();
    
    cout<<endl;
    cout<<"-------------------------------"<<endl;
    if(L1.isPalindrome())
        cout<<"List#1 is Palindrome"<<endl;
    else
        cout<<"List#1 is not Palindrome"<<endl;
    
    if(L2.isPalindrome())
        cout<<"List#2 is Palindrome"<<endl;
    else
        cout<<"List#2 is not Palindrome"<<endl;

    cout<<endl;
    cout<<"-------------------------------"<<endl;
    if(areListsEqual(L1, L2))
        cout<<"List#1 and List#2 are equal"<<endl;
    else
        cout<<"List#1 and List#2 are not equal"<<endl;

    return 0;
}

