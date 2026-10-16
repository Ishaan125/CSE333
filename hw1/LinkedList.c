/*
 * Copyright ©2026 Justin Hsia. All rights reserved.
 * Permission is hereby granted to students registered for University of
 * Washington CSE 333 for use solely during Autumn Quarter 2026 for
 * purposes of the course. No other use, copying, distribution, or
 * modification is permitted without prior written consent. Copyrights
 * for third-party components of this work must be honored. Instructors
 * interested in reusing these course materials should contact the
 * authors.
 *
 * Generating code using AI (e.g., chatbot, agent) is forbidden for 333
 * assignments. Reach out to the course staff if you have any questions!
 */

#include "LinkedList.h"

#include <stdio.h>
#include <stdlib.h>

#include "CSE333.h"
#include "LinkedList_priv.h"


///////////////////////////////////////////////////////////////////////////////
// LinkedList implementation.

LinkedList* LinkedList_Allocate(void) {
  // Allocate the linked list record.
  LinkedList* ll = (LinkedList*) malloc(sizeof(LinkedList));
  Verify333(ll != NULL);

  // STEP 1: initialize the newly allocated record structure.
  ll->num_elements = 0;
  ll->head = NULL;
  ll->tail = NULL;

  // Return our newly minted linked list.
  return ll;
}

void LinkedList_Free(LinkedList* list,
                     LLPayloadFreeFnPtr payload_free_function) {
  Verify333(list != NULL);
  Verify333(payload_free_function != NULL);

  // STEP 2: sweep through the list and free all of the nodes' payloads
  // (using the payload_free_function supplied as an argument) and
  // the nodes themselves.

  LinkedListNode* current = list->head;
  while (current != NULL) {
    LinkedListNode* next_node = current->next;
    payload_free_function(current->payload);
    free(current);
    current = next_node;
  }

  // free the LinkedList
  free(list);
}

int LinkedList_NumElements(LinkedList* list) {
  Verify333(list != NULL);
  return list->num_elements;
}

void LinkedList_Push(LinkedList* list, LLPayload_t payload) {
  Verify333(list != NULL);

  // Allocate space for the new node.
  LinkedListNode* ln = (LinkedListNode*) malloc(sizeof(LinkedListNode));
  Verify333(ln != NULL);

  // Set the payload
  ln->payload = payload;

  if (list->num_elements == 0) {
    // Degenerate case; list is currently empty
    Verify333(list->head == NULL);
    Verify333(list->tail == NULL);
    ln->next = ln->prev = NULL;
    list->head = list->tail = ln;
    list->num_elements = 1;
  } else {
    // STEP 3: typical case; list has >=1 elements
    ln->next = list->head;
    ln->prev = NULL;
    list->head->prev = ln;
    list->head = ln;
    list->num_elements++;
  }
}

bool LinkedList_Pop(LinkedList* list, LLPayload_t* payload_ptr) {
  Verify333(payload_ptr != NULL);
  Verify333(list != NULL);

  // STEP 4: implement LinkedList_Pop.  Make sure you test for
  // an empty list and fail.  If the list is non-empty, there
  // are two cases to consider: (a) a list with a single element in it
  // and (b) the general case of a list with >=2 elements in it.
  // Be sure to call free() to deallocate the memory that was
  // previously allocated by LinkedList_Push().
  if (list->num_elements == 0) {
    return false;  // List is empty, cannot pop
  }

  LinkedListNode* node_to_pop = list->head;
  *payload_ptr = node_to_pop->payload;  // Save the payload
  if (list->num_elements == 1) {
    list->head = list->tail = NULL;
  } else {
    list->head = node_to_pop->next;
    list->head->prev = NULL;
  }

  free(node_to_pop);
  list->num_elements--;
  return true;
}

void LinkedList_Append(LinkedList* list, LLPayload_t payload) {
  Verify333(list != NULL);

  // STEP 5: implement LinkedList_Append.  It's kind of like
  // LinkedList_Push, but obviously you need to add to the end
  // instead of the beginning.

  LinkedListNode* ln = (LinkedListNode*) malloc(sizeof(LinkedListNode));
  Verify333(ln != NULL);
  ln->payload = payload;
  ln->next = NULL;
  ln->prev = list->tail;

  if (list->tail != NULL) {
    list->tail->next = ln;
  } else {
    list->head = ln;
  }
  list->tail = ln;
  list->num_elements++;
}

void LinkedList_Sort(LinkedList* list, bool ascending,
                     LLPayloadComparatorFnPtr comparator_function) {
  Verify333(list != NULL);
  if (list->num_elements < 2) {
    // No sorting needed.
    return;
  }

  // We'll implement bubble sort: nice and easy, and nice and slow.
  int swapped;
  do {
    LinkedListNode* cur_node;

    swapped = 0;
    cur_node = list->head;
    while (cur_node->next != NULL) {
      int compare_result = comparator_function(cur_node->payload,
                                               cur_node->next->payload);
      if (ascending) {
        compare_result *= -1;
      }
      if (compare_result < 0) {
        // Bubble-swap the payloads.
        LLPayload_t tmp;
        tmp = cur_node->payload;
        cur_node->payload = cur_node->next->payload;
        cur_node->next->payload = tmp;
        swapped = 1;
      }
      cur_node = cur_node->next;
    }
  } while (swapped);
}


///////////////////////////////////////////////////////////////////////////////
// LLIterator implementation.

LLIterator* LLIterator_Allocate(LinkedList* list) {
  Verify333(list != NULL);

  // OK, let's manufacture an iterator.
  LLIterator* li = (LLIterator*) malloc(sizeof(LLIterator));
  Verify333(li != NULL);

  // Set up the iterator.
  li->list = list;
  li->node = list->head;

  return li;
}

void LLIterator_Free(LLIterator* iter) {
  Verify333(iter != NULL);
  free(iter);
}

bool LLIterator_IsValid(LLIterator* iter) {
  Verify333(iter != NULL);
  Verify333(iter->list != NULL);

  return (iter->node != NULL);
}

bool LLIterator_Next(LLIterator* iter) {
  Verify333(iter != NULL);
  Verify333(iter->list != NULL);
  Verify333(iter->node != NULL);

  // STEP 6: try to advance iterator to the next node and return true if
  // you succeed, false otherwise
  // Note that if the iterator is already at the last node,
  // you should move the iterator past the end of the list

  if (iter->node->next != NULL) {
    iter->node = iter->node->next;
    return true;
  }
  iter->node = NULL;  // Move past the end of the list
  return false;
}

void LLIterator_Get(LLIterator* iter, LLPayload_t* payload) {
  Verify333(iter != NULL);
  Verify333(iter->list != NULL);
  Verify333(iter->node != NULL);

  *payload = iter->node->payload;
}

bool LLIterator_Remove(LLIterator* iter,
                       LLPayloadFreeFnPtr payload_free_function) {
  Verify333(iter != NULL);
  Verify333(iter->list != NULL);
  Verify333(iter->node != NULL);

  // STEP 7: implement LLIterator_Remove.  This is the most
  // complex function you'll build.  There are several cases
  // to consider:
  // - degenerate case: the list becomes empty after deleting.
  // - degenerate case: iter points at head
  // - degenerate case: iter points at tail
  // - fully general case: iter points in the middle of a list,
  //                       and you have to "splice".
  //
  // Be sure to call the payload_free_function to free the payload
  // the iterator is pointing to, and also free any LinkedList
  // data structure element as appropriate.

  Verify333(payload_free_function != NULL);
  payload_free_function(iter->node->payload);
  // The list becomes empty after deleting.
  if (iter->node == iter->list->head && iter->node == iter->list->tail) {
    free(iter->node);
    iter->list->head = NULL;
    iter->list->tail = NULL;
    iter->node = NULL;
    iter->list->num_elements--;
    return false;  // List is now empty, iterator is invalid
  } else if (iter->node == iter->list->head) {
    iter->list->head = iter->node->next;
    iter->list->head->prev = NULL;
    free(iter->node);
    iter->node = iter->list->head;  // Move to the new head
  } else if (iter->node == iter->list->tail) {
    iter->list->tail = iter->node->prev;
    iter->list->tail->next = NULL;
    free(iter->node);
    iter->node = iter->list->tail;  // Move to the new tail
  } else {
    iter->node->prev->next = iter->node->next;
    iter->node->next->prev = iter->node->prev;
    LinkedListNode* next_node = iter->node->next;
    free(iter->node);
    iter->node = next_node;  // Move to the next node
  }

  iter->list->num_elements--;
  return true;
}


///////////////////////////////////////////////////////////////////////////////
// Helper functions

bool LLSlice(LinkedList* list, LLPayload_t* payload_ptr) {
  Verify333(payload_ptr != NULL);
  Verify333(list != NULL);

  // STEP 8: implement LLSlice.

  if (list->num_elements == 0) {
    return false;  // List is empty, cannot slice
  }

  LinkedListNode* node_to_pop = list->tail;
  *payload_ptr = node_to_pop->payload;

  if (list->num_elements == 1) {
    list->head = list->tail = NULL;  // List becomes empty
  } else {
    list->tail = list->tail->prev;
    list->tail->next = NULL;
  }

  free(node_to_pop);
  list->num_elements--;
  return true;
}

void LLIteratorRewind(LLIterator* iter) {
  iter->node = iter->list->head;
}
