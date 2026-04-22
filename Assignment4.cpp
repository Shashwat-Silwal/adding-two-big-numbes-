// 25006980 Shashwat Silwal
#include <iostream>
#include <string>
#include <stdio.h>
using namespace std;

template <class T>
class List
{
private:
    struct Node
    {
        T data; 
        Node *next;
    };
    Node *front, *current;

public:
    List();
    ~List();
    void AddtoFront(T newthing);
    bool FirstItem(T &item);
    bool NextItem(T &item);
};

template <class T>
List<T>::List()
{ 
    front = NULL;
    current = NULL;
}

template <class T>
List<T>::~List()
{
    Node *temp;
    while (front != NULL)
    { 
        temp = front;
        front = front->next;
        delete temp;
    }
}

template <class T>
void List<T>::AddtoFront(T newthing)
{
    Node *temp;
    temp = new Node;
    temp->data = newthing;
    temp->next = front;
    front = temp;
}

template <class T>
bool List<T>::FirstItem(T &item)
{
    if (front == NULL)
    {
        return false;
    }
    item = front->data;
    current = front;
    return true;
}

template <class T>
bool List<T>::NextItem(T &item)
{
    current = current->next;
    if (current == NULL)
    {
        return false;
    }
    item = current->data;
    return true;
}
// this is the main function two add two big numbers digit by digit, it takes 3 list as parameter, the first 2 are the once that gets added and the 3rd one is for result
void addBigNumbers(List<int> &List1, List<int> &List2, List<int> &List3)
{
    int carry = 0;
    int digit1 = 0, digit2 = 0, sum, digit;
    // the booleans returns true if there is item in  list1 and list 2
    bool hasdigitin1 = List1.FirstItem(digit1);
    bool hasdigitin2 = List2.FirstItem(digit2);

    // the while loop runs if any of the list has item or the value of carry is more than 0. Could have said carry = 1 coz the sum of max 2 digit 9 + 9 is 18, means the carry can't be more than 1
    while (hasdigitin1 || hasdigitin2 || carry > 0)
    {
        sum = digit1 + digit2 + carry;
        // the digit stores the one's part of the sum means ex 18, it will store 8
        digit = sum % 10;
        List3.AddtoFront(digit); // digit gets added to list 3

        // the if checks for sum, if it's 9 or smallers resulting in carry = 0 and else carry = sum/10 to get the ten's part
        if (sum <= 9)
        {
            carry = 0;
        }
        else
        {
            carry = sum / 10;
        }
        // after the sum I initialized digit 1 and 2 back to zero
        digit1 = 0;
        digit2 = 0;
        // the followign if check if there is any more digits remaining in lists, if there is then get the next one
        if (hasdigitin1) hasdigitin1 = List1.NextItem(digit1);
        if (hasdigitin2) hasdigitin2 = List2.NextItem(digit2);
    }
}

int main()
{
    // first I created the tree lists
    List<int> L1;
    List<int> L2;
    List<int> L3;
    string number_A, number_B; // number A store the string of numbers present by user for list 1, and B will do for list 2
    cin >> number_A >> number_B;

    // I found that the length returns size_t so instead of int I used size_t as data type
    for (size_t i = 0; i < number_A.length(); i++)
    {
        L1.AddtoFront(number_A[i] - '0'); // this adds all the numbers into L1, number_A[i] - '0' this is done so that it stores the no. not ASCII
    }
    for (size_t i = 0; i < number_B.length(); i++)
    {
        L2.AddtoFront(number_B[i] - '0'); // same as above but for l2
    }
    // the function to add the two numbers
    addBigNumbers(L1, L2, L3);
    // this I just copied the same as slides, it prints the list.
    bool ok;
    int x;
    ok = L3.FirstItem(x);
    while (ok)
    {
        printf("%i", x);
        ok = L3.NextItem(x);
    }
}