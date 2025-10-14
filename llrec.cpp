#include "llrec.h"

//*********************************************
// Provide your implementation of llpivot below
//*********************************************

// Runs on O(n) because goes through each node in head and does a constant time check 
// for each of those nodes
void llpivot(Node *&head, Node *&smaller, Node *&larger, int pivot) {
  /* base case likely when head == NULL, by now smaller
  and larger will have been filled after moving contents from head list */
  if (head == NULL) {
    smaller = NULL;
    larger = NULL;
    return;
    // recursively call till at the end of the list and work backwards?
    // will go from back but add to front each time so i think still stays in order 
  } else {
    llpivot(head->next, smaller, larger, pivot);
    checkAndAdd(head, smaller, larger, pivot);
    // head = NULL;
  }
}
void checkAndAdd(Node *&head, Node *&smaller, Node *&larger, int pivot) {
  if (head->val <= pivot) {
    // if smaller is empty
    if (smaller == NULL) {
      smaller = head;
      smaller->next = NULL;
    } else {
      // add to front of the list bc adding to back will take more time
      head->next = smaller;
      smaller = head;
      // head = NULL;
    }
  } else if (head->val > pivot) {
      if (larger == NULL) {
        larger = head;
        larger->next = NULL;
      } else {
        // add to front of the list bc adding to back will take more time
        head->next = larger;
        larger = head;
        // head = NULL;
      }
  }
  head = NULL;
}
