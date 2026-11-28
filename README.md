# Help Desk Ticket System

## Project Description

This project is a simple ticket management system for a university IT help desk. Students can submit requests for problems such as password resets, Wi-Fi issues and broken printers.

The purpose of this project is to use stacks and queues to manage these requests. Tickets are served in the order they arrive, but they can also be searched for or cancelled if needed.

## Class Design

### Ticket

The Ticket class stores the information for each ticket:

- Ticket ID
- Student name
- Category of the problem
- Minutes needed to solve the problem

### TicketQueue

The TicketQueue class uses a circular array to store waiting tickets. It follows the First In, First Out (FIFO) rule, meaning that the first ticket added is the first ticket served.

The queue is used to add, serve, print, search and cancel tickets.

### ActionStack

The ActionStack class uses a linked list to store previous actions. It follows the Last In, First Out (LIFO) rule, meaning that the most recent action is the first one removed from the stack.

The stack stores information about tickets that have been added, served or cancelled. This information will be used to implement the undo command in M3.

## Milestone 1 – Data Structures

For this milestone, we created the Ticket, TicketQueue and ActionStack classes. We implemented our own queue and stack instead of using the built-in C++ stack and queue libraries.

We also tested the data structures with empty queues, queues with one ticket and full queues.

## Milestone 2 – Commands

The following commands were implemented:

| Command | Description |
|---|---|
| add | Adds a new ticket to the back of the queue. |
| serve | Removes and serves the first ticket in the queue. |
| print | Displays all waiting tickets and their total service time. |
| search id | Finds a ticket using its ticket ID. |
| search name | Finds tickets using the student's name. |
| cancel | Removes a ticket without changing the order of the remaining tickets. |
| exit | Closes the program. |

The search commands also display the position of the ticket in the queue and its estimated waiting time. The waiting time is calculated by adding the minutes needed for all tickets in front of it.

## Time Complexity

| Operation | Time Complexity |
|---|---|
| Add ticket | O(1) |
| Serve ticket | O(1) |
| Print tickets | O(n) |
| Search by ID | O(n) |
| Search by name | O(n) |
| Cancel ticket | O(n) |
| Stack push | O(1) |
| Stack pop | O(1) |

Here, n represents the number of tickets in the queue.

## How to Compile and Run

Compile the program:

```
g++ -std=c++17 src/main.cpp -o helpdesk
```

Run the program:

```
./helpdesk
```

## Sample Session

For example, suppose three tickets are added to the queue:

| ID | Student | Category | Minutes |
|---|---|---|---|
| 1 | John | Wi-Fi | 10 |
| 2 | Sarah | Password Reset | 5 |
| 3 | Michael | Printer | 15 |

The total service time for the queue is 30 minutes.

If we search for ticket 3, its position is 3 and its estimated waiting time is 15 minutes.

If ticket 2 is cancelled, tickets 1 and 3 remain in the queue in their original order.

## Testing

The following cases were tested during M1 and M2:

- Empty queue
- Queue with one ticket
- Full queue
- Adding and serving tickets
- Searching by ID and name
- Cancelling the first, middle and last tickets
- Maintaining the correct ticket order
- Pushing and popping actions from the stack

To run the unit tests:

```
g++ -std=c++17 tests/test_queue.cpp -o test_queue
./test_queue
```

## Milestone 3 – Undo and File Handling

To be completed in the next milestone.

## Milestone 4 – Simulation

To be completed in the next milestone.

## Project Progress

- [x] M1 – Data structures
- [x] M2 – Commands
- [ ] M3 – Undo and file handling
- [ ] M4 – Simulation and final documentation
