#ifndef STACK_H
#define STACK_H

#include <vector>
#include <stdexcept>

// Use inheritance from std::vector (choose public/private) as appropriate
template <typename T>
// private inheritance because "a stack is not truly a vector" - will have
// access to vector functions inside class but not when calling stack class
// if was able to call vector functions, then no aspect of abstraction
class Stack : private std::vector<T>
{
public:
    Stack();
    ~Stack();
    bool empty() const;
    size_t size() const;
    void push(const T& item);
    void pop();  // throws std::underflow_error if empty
    const T& top() const; // throws std::underflow_error if empty
    // Add other members only if necessary
};

template <typename T>
Stack<T>::Stack() {
    
}

template <typename T>
Stack<T>::~Stack() {

}

template <typename T>
bool Stack<T>::empty() const {
   return std::vector<T>::empty();
}

template <typename T>
size_t Stack<T>::size() const {
    return std::vector<T>::size();
}

template <typename T>
void Stack<T>::push(const T& item) {
    std::vector<T>::push_back(item);
}


/* definition in <stdexcept> underflow_error( const std::string& what_arg ); 
so need to pass string?*/
template <typename T>
void Stack<T>::pop() {
    if (std::vector<T>::empty() == true) {
        throw std::underflow_error("Empty stack");
    } else {
        // basically from the "top" because LIFO
        std::vector<T>::pop_back();
    }
}

template <typename T>
const T& Stack<T>::top() const {
    if (std::vector<T>::empty() == true) {
        throw std::underflow_error("Empty stack");
    } else {
        // basically from the "top" because LIFO
        return std::vector<T>::back();
    }
}


#endif