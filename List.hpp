#ifndef LIST_HPP
#define LIST_HPP
/* List.hpp
 *
 * doubly-linked, double-ended list with Iterator interface
 * EECS 280 List/Editor Project
 */

#include <iostream>
#include <iterator> //std::bidirectional_iterator_tag
#include <cassert>  //assert


template <typename T>
class List {
  //OVERVIEW: a doubly-linked, double-ended list with Iterator interface
public:
  void rotate (int n) {
    Node * first_node = first;
    int counter = 0;
    while (counter != n) {
      curr = curr->next;
      counter++
    }
    if (curr->next == nullptr) {return;}
    else {
      Node *old_last = last;
      Node *new_first = curr->next;
      curr->next = nullptr;
      last = curr;
      new_first->prev = nullptr;
      old_last->next = first;
      first = new_first;
    }
  }

  //EFFECTS:  returns true if the list is empty
  bool empty() const{
    if(first == nullptr) {
      return true;
    }
    else {
      return false;
    }
  }

  //EFFECTS: returns the number of elements in this List
  //HINT:    Traversing a list is really slow. Instead, keep track of the size
  //         with a private member variable. That's how std::list does it.
  int size() const {
    return size_list;
  }

  //REQUIRES: list is not empty
  //EFFECTS: Returns the first element in the list by reference
  T & front() {
    assert(!empty());
    return first->datum;
  }

  //REQUIRES: list is not empty
  //EFFECTS: Returns the last element in the list by reference
  T & back(){
    assert(!empty());
    return last->datum;
  }

  //EFFECTS:  inserts datum into the front of the list
  void push_front(const T &datum) {
    Node *p = new Node;
    p->datum = datum;
    p->prev = nullptr;
    p->next = first;

    if (empty()) {
      first = p;
      last = p;
    }
    else {
      first->prev = p;
      first = p;
    }
    size_list++;
  }

  //EFFECTS:  inserts datum into the back of the list
  void push_back(const T &datum){
    Node *p = new Node;
    p->datum = datum;
    p->next = nullptr;
    p->prev = last;

    if (empty()) {
      first = last = p;
    }
    else {
      last->next = p;
      last = p;
    }
    size_list++;
  }

  //REQUIRES: list is not empty
  //MODIFIES: invalidates all iterators to the removed element
  //EFFECTS:  removes the item at the front of the list
  void pop_front(){  
    assert(!empty());
    Node *delete_node = first;
    if (first == last) {
      first = last = nullptr;
    }
    else {
      first = first->next;
      first->prev = nullptr;
    }
    delete delete_node;
    size_list--;
  }

  //REQUIRES: list is not empty
  //MODIFIES: invalidates all iterators to the removed element
  //EFFECTS:  removes the item at the back of the list
  void pop_back(){
    assert(!empty());
    Node *delete_node = last;

    if (first == last) {
      first = last = nullptr;
    }
    else {
      last = last->prev;
      last->next = nullptr;
    }

    delete delete_node;
    size_list--;
  }

  //MODIFIES: invalidates all iterators to the removed elements
  //EFFECTS:  removes all items from the list
  void clear(){
    while (!empty()) {
      pop_front();
    }
  }

  // You should add in a default constructor, destructor, copy constructor,
  // and overloaded assignment operator, if appropriate. If these operations
  // will work correctly without defining these, you should omit them. A user
  // of the class must be able to create, copy, assign, and destroy Lists.
  
  // default constructor
  List() : first(nullptr), last(nullptr), size_list(0) {}
  
  // destructor
  ~List() {
    clear();
  }
  List(const List &other):first(nullptr), last(nullptr){
    copy_all(other);
  }
  List & operator=(const List &other){
    if(this==&other){ return *this;}
    clear();
    copy_all(other);
    return *this;
  }

  
private:
  //a private type
  struct Node {
    Node *next;
    Node *prev;
    T datum;
  };

  //REQUIRES: list is empty
  //EFFECTS:  copies all nodes from other to this
  void copy_all(const List<T> &other){
    for(Node *np=other.first;np;np=np->next){
      push_back(np->datum);
    }

  }

  Node *first;   // points to first Node in list, or nullptr if list is empty
  Node *last;    // points to last Node in list, or nullptr if list is empty
  int size_list = 0; //size of the list

public:
  ////////////////////////////////////////
  class Iterator {
  public:
    //OVERVIEW: Iterator interface to List

    // Add a default constructor here. The default constructor must set both
    // pointer members to null pointers.
    Iterator(): list_ptr(nullptr), node_ptr(nullptr) {};




    // Add custom implementations of the destructor, copy constructor, and
    // overloaded assignment operator, if appropriate. If these operations
    // will work correctly without defining these, you should omit them. A user
    // of the class must be able to copy, assign, and destroy Iterators.
    //NOT NEEDED


    // Your iterator should implement the following public operators:
    // *, ++ (both prefix and postfix), == and !=.
    // Equality comparisons must satisfy the following rules:
    // - two default-constructed iterators must compare equal
    // - a default-constructed iterator must compare unequal to an
    //   iterator obtained from a list, even if it is the end iterator
    // - two iterators to the same location in the same list must
    //   compare equal
    // - two iterators to different locations in the same list must
    //   compare unequal
    // - comparing iterators obtained from different lists results in
    //   undefined behavior
    //   - Your implementation can handle this however you like, but
    //     don't assume any particular behavior in your test cases --
    //     comparing iterators from different lists essentially
    //     violates the REQURES clause.
    // Note: comparing both the list and node pointers should be
    // sufficient to meet these requirements.

    T & operator*() const{
      assert (node_ptr);
      return node_ptr->datum;
    }

    Iterator & operator++() {
      assert(node_ptr);
      node_ptr = node_ptr->next;
      return *this;
    }

    Iterator operator++(int /*postfix*/) {
      Iterator copy = *this;
      operator++();
      return copy;
    }

    bool operator==(Iterator rhs) const {
      return node_ptr == rhs.node_ptr && list_ptr == rhs.list_ptr;
    }

    bool operator!=(Iterator rhs) const {
      return !(*this == rhs);
    }


    // Type aliases required to work with STL algorithms. Do not modify these.
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    // This operator will be used to test your code. Do not modify it.
    // REQUIRES: Iterator is decrementable. All iterators associated with a
    //           list are decrementable, including end iterators, except for
    //           begin iterators (those equal to begin() on the list)
    // EFFECTS:  moves this Iterator to point to the previous element
    //           and returns a reference to this Iterator
    Iterator& operator--() { // prefix -- (e.g. --it)
      assert(list_ptr);
      assert(*this != list_ptr->begin());
      if (node_ptr) {
        node_ptr = node_ptr->prev;
      } else { // decrementing an end Iterator moves it to the last element
        node_ptr = list_ptr->last;
      }
      return *this;
    }

    // This operator will be used to test your code. Do not modify it.
    // REQUIRES: Iterator is decrementable. All iterators associated with a
    //           list are decrementable, including end iterators, except for
    //           begin iterators (those equal to begin() on the list)
    // EFFECTS:  moves this Iterator to point to the previous element
    //           and returns a copy of the original Iterator
    Iterator operator--(int /*dummy*/) { // postfix -- (e.g. it--)
      Iterator copy = *this;
      operator--();
      return copy;
    }

    // REQUIRES: Iterator is dereferenceable
    // EFFECTS: returns the underlying element by pointer
    // NOTE: T must be a class type to use the syntax it->. If T has a
    //       member variable f, then it->f accesses f on the
    //       underlying T element.
    T* operator->() const {
      return &operator*();
    }

  private:
    const List *list_ptr; //pointer to the List associated with this Iterator
    Node *node_ptr; //current Iterator position is a List node
    // add any additional necessary member variables here


    // add any friend declarations here
    friend class List;

    // construct an Iterator at a specific position in the given List
    Iterator(const List *lp, Node *np):list_ptr(lp),node_ptr(np){};

  };//List::Iterator
  ////////////////////////////////////////

  // return an Iterator pointing to the first element
  Iterator begin() const{
    return Iterator(this,first);
  }

  // return an Iterator pointing to "past the end"
  Iterator end() const{
    return Iterator(this, nullptr);
  }

  //REQUIRES: i is a valid, dereferenceable iterator associated with this list
  //MODIFIES: invalidates all iterators to the removed element
  //EFFECTS: Removes a single element from the list container.
  //         Returns An iterator pointing to the element that followed the
  //         element erased by the function call
  Iterator erase(Iterator i) {
    assert(i.node_ptr);
    Node* curr = i.node_ptr;
    Node* prev = curr->prev;
    Node* next = curr->next;

    if (curr->prev != nullptr) {
      prev->next = next;
    }
    else {
      first = next;
    }

    if (curr->next != nullptr) {
      next->prev = prev;
    }
    else {
      last = prev;
    }
    
    delete curr;
    size_list--;

    return Iterator(this, next);
  }

  //REQUIRES: i is a valid iterator associated with this list
  //EFFECTS: Inserts datum before the element at the specified position.
  //         Returns an iterator to the the newly inserted element.
  Iterator insert(Iterator i, const T &datum){
    //Sets the current, previous, and next nodes of the iterator
    Node *curr = i.node_ptr;
    Node *prev;

    if (curr != nullptr) {
      prev = curr->prev;
    }
    else {
      prev = last;
    }

    //Creates new nodes
    Node *insert = new Node;
    //Assigns datum value to this node
    insert->datum = datum;
    //Places it before the current value, and makes its previous value the previous value before the current
    insert->next = curr;
    insert->prev = prev;

    if(prev) {
      prev->next = insert;
    }
    else {
      first = insert;
    }

    if(curr) {
      curr->prev = insert;
    }
    else {
      last = insert;
    }

    size_list++;
    return Iterator(this, insert);
  }
};//List


////////////////////////////////////////////////////////////////////////////////
// Add your member function implementations below or in the class above
// (your choice). Do not change the public interface of List, although you
// may add the Big Three if needed.  Do add the public member functions for
// Iterator.


#endif // Do not remove this. Write all your code above this line.