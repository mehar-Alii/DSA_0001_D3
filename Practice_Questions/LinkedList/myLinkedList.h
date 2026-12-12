template <class T>
class myLinkedList:public LinkedList<T>
{
public:
  myLinkedList(): LinkedList<T>(){}
  myLinkedList(const myLinkedList<T> & mll): LinkedList<T>(mll){}
  void insertAtLast(T);
  void insertAtFirst(T);
  void display();
  T removeFromFirst();
  T removeFromLast();
  bool search(T v);
  bool isEmpty();
  void read(istream &);
  void write(ostream &);
  void deleteValue(T v);
  T peek(int pos); // returns the value at pos(ition)
  T get(int pos); // removes and returns the value at pos(ition)
  void put(int pos, T value); // puts the given value at pos(ition)
  int getSize(); // returns size of the linked list
  void swap(int xi, int yi);// Swaps the values at position xi and yi
  void sort(bool asc);
};
template <class T>
istream & operator >> (istream & rd, myLinkedList<T> & mll)
{
  mll.read(rd);
  return rd;
}

template <class T>
ostream & operator << (ostream & wr, myLinkedList<T> & mll)
  {
    mll.write(wr);
    return wr;
}

template <class T>
bool myLinkedList<T>::isEmpty()
{
  return LinkedList<T>::first==nullptr && LinkedList<T>::last==nullptr;
}

template <class T>
void myLinkedList<T>::read(istream & r)
{
  
}

template <class T>
void myLinkedList<T>::write(ostream & w)
{
  if (LinkedList<T>::first == nullptr && LinkedList<T>::last == nullptr)
    {
      w << "->\n";
      return;
    }
  Node<T> * t = LinkedList<T>::first;
  while (1)
    {
      w << t->data;
      w << " -> ";
      t = t->next;
      if (t == nullptr)
	{
	  //cout << "nullptr";
	  break;
	}
    }
  w << endl;
}

template <class T>
T myLinkedList<T>::removeFromLast()
{
  if (LinkedList<T>::first==nullptr && LinkedList<T>::last == nullptr) //empty linked list
    {
      cout << "LL is empty; returing....." << endl;
      T * a = new T;
      return *a;
    }
  else if (LinkedList<T>::first == LinkedList<T>::last) //single node case
    {
      T returingValue = LinkedList<T>::first->data;
      delete LinkedList<T>::last;
      LinkedList<T>::first = nullptr;
      LinkedList<T>::last = nullptr;
      return returingValue;
    }
  else
    {
      Node<T> *t = this->first;
      while(1)
        {
	  if (t->next == this->last)
	    {
	      break;
	    }
	  t = t->next;
        }

      T returingValue = this->last->data;
      delete LinkedList<T>::last;
      if (t != nullptr)
      {
          t->next = nullptr;
      }
      LinkedList<T>::last = t;
      return returingValue;
    }
}

template <class T>
T myLinkedList<T>::removeFromFirst()
{
  if (LinkedList<T>::first==nullptr && LinkedList<T>::last == nullptr) //empty linked list
    {
      cout << "LL is empty; returing ...." << endl;
      T * a = new T;
      return *a;   
    }
  else if (LinkedList<T>::first == LinkedList<T>::last) //single node case
    {
      T returingValue = LinkedList<T>::first->data;
      delete LinkedList<T>::last;
      LinkedList<T>::first = nullptr;
      LinkedList<T>::last = nullptr;
      return returingValue;
    }
  else
    {
      T returingValue = LinkedList<T>::first->data;
      Node<T> *t = LinkedList<T>::first;
      LinkedList<T>::first = LinkedList<T>::first->next;
      delete t;
      t = nullptr;
      return returingValue;
    }
}

template <class T>
void myLinkedList<T>::display()
{
  if (LinkedList<T>::first == nullptr && LinkedList<T>::last == nullptr)
    {
      cout << "->\n";
      return;
    }
  Node<T> * t = LinkedList<T>::first;
  while (1)
    {
      cout << t->data;
      cout << " -> ";
      t = t->next;
      if (t == nullptr)
	{
	  //cout << "nullptr";
	  break;
	}
    }
  cout << endl;
}

template <class T>
void myLinkedList<T>::insertAtFirst(T value)
{
  Node<T> *nn = new Node<T>;
  nn->data = value;
  nn->next = nullptr;
  if (LinkedList<T>::first==nullptr && LinkedList<T>::last == nullptr) //first node case
    {
      LinkedList<T>::first = nn;
      LinkedList<T>::last = nn;
    }
  else // for all Nodes other than the LinkedList<T>::first
    {
      nn->next = LinkedList<T>::first;
      LinkedList<T>::first = nn;
    }
}

template <class T>
void myLinkedList<T>::insertAtLast(T value)
{
  Node<T>*nn = new Node<T>;
  nn->data = value;
  nn->next = nullptr;
  if (LinkedList<T>::first==nullptr && LinkedList<T>::last == nullptr) //first node case
    {
      LinkedList<T>::first = nn;
      LinkedList<T>::last = nn;
    }
  else // for all Nodes other than the first
    {
      LinkedList<T>::last->next = nn;
      LinkedList<T>::last = nn;
    }
}

template <class T>
bool myLinkedList<T>::search(T v)
{
  if(isEmpty())
    {
      return false;
    }
  Node<T> * t = LinkedList<T>::first;
  while(1) 
    {
       if(t->next == nullptr)
	{
	  return false;
	}
      if(t->data == v)
	{
	  return true;
	}
     
    }
}

template <class T>
void myLinkedList<T>::sort(bool asc)
{
  int size = getSize();
  bool B  = asc;
    for(int i = 0; i < size; i++)
       {
            for(int j = 1; j < size; j++)
            {
	    int a = peek(j);
	    int b = peek(j + 1);
	    asc?B = a > b: B = b > a;
	    if(B)
	    {
	      swap(j, j);
	    }
            }
      }
}

template <class T>
T myLinkedList<T>::get(int position) // removes and returns the value at pos(ition)
{
    int size = getSize();
  if(position <= 0 ||position > size)
    {
      cout << position << " is negative zero or negative and not allowed\n";
      return -9999;
    }
  if(position == 1)
    {
      return removeFromFirst();
    }
  
  if(position == size)
    {
      return removeFromLast();
    }

  Node<T> * t = LinkedList<T>::first;
  Node<T>* t2 = t;
  int count = 0;
  // 458 -> 10 -> 0 -> -3 -> 99 -> 1024 -> 
  for(int i = 1; i < position; i++)
    {
      t2 = t;
      t = t->next;
      
      count++;
    }
  int v = t->data;
  
  if(count == position - 1) // at  the right position
    {
      t2->next = t->next;
      /*
      if (position == 2)
      {
          first->next = t2;
      }
      */
      delete t;
      t = nullptr;
      // = t2;
    }
  return v;
}

template <class T>
T myLinkedList<T>::peek(int position) // returns the value at pos(ition)
{
    int size = getSize();
  if(position <= 0 ||position > size)
    {
      cout << position << " is negative zero or negative and not allowed\n";
      return *(new T);
    }
  if(position == 1)
    {
      return LinkedList<T>::first->data;
    }
  
  if(position == size)
    {
      return LinkedList<T>::last->data;
    }

  Node<T> * t = LinkedList<T>::first;
  // 458 -> 10 -> 0 -> -3 -> 99 -> 1024 -> 
  for(int i = 1; i < position; i++)
    {
      t = t->next;
    }
  T v = t->data;
  return v;
}

template <class T>
int myLinkedList<T>::getSize() // returns size of the linked list
{
  int size = 0;
  if(isEmpty())
    {
      return size;
    }
  Node<T> * t = LinkedList<T>::first;
  while(t != nullptr)
    {
      size++;
      t = t->next;
    }
  return size;
}

template <class T>
void myLinkedList<T>::put(int pos, T value) // puts the given value at pos(ition)
{
  int size = getSize();
  if(isEmpty() || pos <= 0 || pos > size + 1)
    {
      cout << "list is empty or is negative or zero pos or greatr than size \n";
      return;
    }
  int i = 0;

  if(pos == 1) 
    {
      insertAtFirst(value);
      return;
    }
  if(pos == size + 1)
    {
      insertAtLast(value);
      return;
    }
  Node<T> * n = new Node<T>;
  n->data = value;
  n->next = nullptr;
  Node<T> * t = LinkedList<T>::first;
  int times = pos;
  Node<T> * t2 = t;
  // 11 -> 2 -> 13 -> 14 ->15 wants to put value 12 at  pos 3

  for(i = 1 ; i < times; i++)
    {
      t2 = t;
      t = t->next;
    }

  t2->next = n;
  n->next = t;
}

template <class T>
void myLinkedList<T>::swap(int xi, int yi)// Swaps the values at position xi and yi
{
  T vx = get(xi);
  T vy = get(yi);
  put(yi, vx);
  put(xi, vy);
}

template <class T>
void myLinkedList<T>::deleteValue(T v)
{
  if(first == nullptr)
    {
      cout << "First is nullptr\n";
      return;
    }
  Node * t = first;
  Node * prev = nullptr;
  Node * next = t->next;
  while(t != nullptr)
    {
      prev = t;
      next = t->next;
      if(v == t->data)
	{
	  prev->next = next;
	  delete t;
	  t = nullptr;
	}
      t = next;
    }
}
