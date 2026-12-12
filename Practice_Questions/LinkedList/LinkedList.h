#include "Node.h"
template <class T>
class LinkedList
{
protected:
  Node<T> *first;
  Node<T> *last;
  public:
  Node<T>* copyNode(Node<T>* head);
  void deleteList();
  void copyList(const LinkedList *);
  void copy(const LinkedList & otherList);
  void deleteNode(Node<T>*& head);
  LinkedList(){first = nullptr; last = nullptr;}
  LinkedList(const LinkedList & ll): LinkedList() {copy(ll);}
  const LinkedList & operator = (const LinkedList & );
  virtual ~LinkedList(){deleteList();}
  virtual void insertAtLast(T) = 0;
  virtual void insertAtFirst(T) = 0;
  virtual T removeFromFirst() = 0;
  virtual T removeFromLast() = 0;
  virtual bool isEmpty() = 0;
  virtual void display() = 0;
};

template <class T>
void LinkedList<T>::deleteNode(Node<T>*& head)
{
    Node<T>* temp;

    while (head != nullptr)
    {
        temp = head;
        head = head->next;

        delete temp;
    }
}

template <class T>
Node<T>* LinkedList<T>::copyNode(Node<T>* head)
{
    if (head == nullptr)
        return nullptr;

    Node<T>* newHead = new Node<T>;
    newHead->data = head->data;

    Node<T>* temp = head->next;
    Node<T>* current = newHead;

    while (temp != nullptr)
    {
        Node<T>* newNode = new Node<T>;

        newNode->data = temp->data;
        newNode->next = nullptr;

        current->next = newNode;

        current = newNode;
        temp = temp->next;
    }

    return newHead;
}

template <class T>
const LinkedList<T> & LinkedList<T>::operator = (const LinkedList<T> & ll)
{
  if(this != & ll)
    {
      copy(ll);
    }
  return *this;
}

template <class T>
void LinkedList<T>::deleteList()
{
  deleteNode(first);
  last = nullptr;
}

template <class T>
void LinkedList<T>::copyList(const LinkedList * ll)
{
  first = copyNode(ll->first);
  Node<T> * nn = new Node<T>;
  nn -> next = nullptr;
  nn->data = ll->last->data;
  last =  nn;
}

template <class T>
void LinkedList<T>::copy(const LinkedList<T> & otherList)
{
  Node<T> *newNode; //pointer to create a node
  Node<T> *current; //pointer to traverse the list
  if (first != nullptr)
    {
      deleteList();
    }
  if (otherList.first == nullptr) //otherList is empty
    {
      first = nullptr;
      last = nullptr;
    }
  else
    {
      current = otherList.first; //current points to the
      //list to be copied
      //copy the first node
      first = new Node<T>; //create the node
      first->data = current->data; 
      first->next = nullptr; //set the next field of the node to nullptr
      last = first; //make last point to the first node
      current = current->next; //make current point to the next
      // node
      //copy the remaining list
      while (current != nullptr)
	{
	  newNode = new Node<T>; //create a node
	  newNode->data = current->data; //copy the data
	  newNode->next = nullptr; //set the next of newNode to nullptr
	  last->next = newNode; //attach newNode after last
	  last = newNode; //make last point to the actual last
	  //node
	  current = current->next; //make current point to the
	  //next node
	}//end while
    }//end else
}//end copyLis
