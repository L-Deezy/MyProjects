/*
    Description: This program is a simulation of Nintendo's game Mario Kart.
        In this simulation there will be no items, just old fashion racing.
        First the players pick their racers. The player count goes up as the
        players pick the characters, each racers starts at 50.0 distance
        from the finish line.
        There will be intervals of time passing in the race. In each interval
        all the racers can have their priority decreased ONCE. Not every racer
        will have their priority increased every interval. Each passing of time
        is denoted by DONE.
        Once a racer gets to 0.0 or less priority, they finish the race.
        Their place in the race along with their name is displayed at the time.
        Race is over when all racers finish.

    Input: 1) the racers are chosen, still the key word "END" is reached
           2) Each interval is process which consists of Racer name and their
           new priority till keyword "DONE" is reached or every
           3) Keeps giving input like this till all the racers are done.

    Output: Shows each interval, which racers had their priority updated, if
    a racer has been seen in a interval it displays message showcasing that, 
    if a racer is entered into the input stream but is finished it will display
    a message indicating that. Once each racer finishes they are displayed with
    their ranking.
*/

#include "priorityQ.h"
#include <cstdlib>
#include <stdexcept>
#include <utility>
using namespace std;

/**
 * @brief Default constructor. Initializes an empty priority queue to capacity
 * of 6. Techinically 5 but 0 index node is dummy
 */
template <class t1, class t2>
priorityQ<t1, t2>::priorityQ()
    : heapArray(new priorityType[6]),  // index 0 dummy/not used
      capacity(6),
      size(0) {}


/**
 * @brief Copy constructor. Creates a new priority queue as a copy of another.
 * @param other The priority queue to copy from.
 */
template <class t1, class t2>
priorityQ<t1, t2>::priorityQ(const priorityQ<t1, t2>& copy)
    : heapArray(new priorityType[copy.capacity]),
      capacity(copy.capacity),
      size(copy.size)
{
    for (size_t i = 1; i <= copy.size; ++i) {
        heapArray[i] = copy.heapArray[i];
    }

    itemToPQ = copy.itemToPQ;
}

/**
 * @brief Copy assignment operator. Replaces the contents of this queue with another.
 * @param other The priority queue to copy from.
 * @return Reference to this queue after assignment.
 */
template <class t1, class t2>
const priorityQ<t1, t2>& priorityQ<t1, t2>::operator=(const priorityQ<t1, t2>& rhs) {
    if (this != &rhs) {
        if (capacity < rhs.size + 1) {
            // reallocate if capacity smaller than other array size
            delete [] heapArray;
            heapArray = new priorityType[rhs.size + 1];
            capacity = rhs.size + 1;
        }

        for (size_t i = 1; i <= rhs.size; ++i) {
            heapArray[i] = rhs.heapArray[i];
        }
        size = rhs.size;
        itemToPQ = rhs.itemToPQ;
    }

    return *this;
}

/**
 * @brief Destructor. Releases all allocated resources.
 */
template <class t1, class t2>
priorityQ<t1, t2>::~priorityQ() {
    delete [] heapArray;
    heapArray = nullptr;
    capacity = 0;
    size = 0;
}

/**
 * @brief Inserts a new element into the priority queue.
 * Reallocates the heap if the capacity has been reached to double its capacity
 *
 * @param key The item to insert.
 * @param priority The priority associated with the item.
 */
template <class t1, class t2>
void priorityQ<t1, t2>::push_back(const t1& key, const t2& priority) {
    // reallocate array if capacity has been reached
    if (size == capacity - 1) {
        // compute new capacity and allocate new array
        const size_t new_Capacity = capacity * 2;
        priorityType* new_Array = new priorityType[new_Capacity];

        // copy the data into new array
        for (size_t i = 1; i <= size; ++i) {
            new_Array[i] = heapArray[i];
        }

        delete [] heapArray;
        heapArray = new_Array;
        new_Array = nullptr;
        capacity = new_Capacity;
    }


    ++size;
    itemToPQ[key] = size;   // save index into unordered map
    heapArray[size].key = key;
    heapArray[size].priority = priority;
    bubbleUp(size);
}

/**
 * @brief Removes the element at the front of the queue. Replaces with
 * last element and then that element is bubbled down.
 */
template <class t1, class t2>
void priorityQ<t1, t2>::pop_front() {
    if (isEmpty()) {
        throw std::out_of_range("PriorityQ::pop_front array is empty");
    }
    // remove the first element from map
    itemToPQ.erase(heapArray[1].key);

    // move last element to root and update index in map
    heapArray[1] = heapArray[size];
    itemToPQ[heapArray[1].key] = 1;

    --size;
    bubbleDown(1);
}

/**
 * @brief Decreases the priority of an existing element.
 * @param key The item whose priority to change.
 * @param newPriority The new (lower) priority value.
 */
template <class t1, class t2>
void priorityQ<t1, t2>::decrease_priority(const t1& key, const t2& priority) {
    auto it = itemToPQ.find(key);
    if (it == itemToPQ.end()) {
        throw std::out_of_range(key + "Key is not in priority queue.");
    }

    auto index = it->second;
    heapArray[index].priority = priority;
    bubbleUp(index);
}

/**
 * @brief Gets the priority value of the element at the front.
 * @return The priority of the highest-priority element.
 */
template <class t1, class t2>
t2 priorityQ<t1, t2>::get_front_priority() const {
    if (isEmpty()) {
        throw std::out_of_range("PriorityQ::get_front_priority the array is empty");
    }
    return heapArray[1].priority;
}

/**
 * @brief Gets the key of the element at the front.
 * @return The key of the highest-priority element.
 */
template <class t1, class t2>
t1 priorityQ<t1, t2>::get_front_key() const {
    if (isEmpty()) {
        throw std::out_of_range("PriorityQ::get_front_key the array is empty");
    }
    return heapArray[1].key;
}

/**
 * @brief Checks whether the priority queue is empty.
 * @return true if the queue is empty, false otherwise.
 */
template <class t1, class t2>
bool priorityQ<t1, t2>::isEmpty() const {
    return size == 0;
}

/**
 * @brief Moves an element up the heap until heap order is restored.
 *  Since min-heap we move the smaller priority (better priority) up.
 *
 * @param index The index of the element to move upward.
 */
template <class t1, class t2>
void priorityQ<t1, t2>::bubbleUp(std::size_t index) {
    // two base cases
    if (index == 1)
        return;

    size_t parent = index / 2;
    if (heapArray[index].priority >= heapArray[parent].priority)
        return;

    std::swap(heapArray[index], heapArray[parent]);

    // update index map with new index for each element
    itemToPQ[heapArray[index].key] = index;
    itemToPQ[heapArray[parent].key] = parent;

    bubbleUp(parent);
}

/**
 * @brief Moves an element down the heap until heap order is restored.
 * Since min-heap the larger the priority number the further down the element
 * is pushed.
 *
 * @param index The index of the element to move downward.
 */
template <class t1, class t2>
void priorityQ<t1, t2>::bubbleDown(std::size_t index) {
    size_t left = 2 * index;  // left child
    size_t right = 2 * index + 1;  // right child
    size_t smallest = index;  // the smallest prio between left, right, index

    // if left inbound and left prio less than smallest, smallest is left
    if (left <= size && heapArray[left].priority < heapArray[smallest].priority)
        smallest = left;

    // if right inbound and right prio less than smallest, smallest is right
    if (right <= size && heapArray[right].priority < heapArray[smallest].priority)
        smallest = right;

    if (smallest != index) {
        std::swap(heapArray[index], heapArray[smallest]);

        // update the indexes in the map
        itemToPQ[heapArray[index].key] = index;
        itemToPQ[heapArray[smallest].key] = smallest;

        bubbleDown(smallest);
    }
}