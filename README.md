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
## M3 - Undo and File Management

For Milestone 3, I implemented the undo, load, and save functions in the HelpDesk class.

### Undo
The undo function uses the ActionStack to reverse the most recent action using the Last-In, First-Out (LIFO) principle.

- Undo add: Removes the previously added ticket.
- Undo serve: Returns the served ticket to the front of the queue.
- Undo cancel: Restores the cancelled ticket to its original position.

### Load and Save
The load function reads ticket information from a CSV file and adds the tickets to the queue. The save function writes the remaining tickets to a CSV file while preserving their current order.

Each CSV record contains the ticket ID, student name, category, and estimated service time in minutes.

## M4 - Help Desk Simulation

For Milestone 4, I implemented a simulation to compare waiting times when the help desk operates with one agent versus two agents.

The simulation uses five sample tickets from the tickets.csv file. Tickets are processed in First-In, First-Out (FIFO) order and assigned to the next available agent.

For this simulation, all tickets are assumed to be waiting at the beginning of the day.

### Simulation Results

| Number of Agents | Average Wait (min) | Longest Wait (min) |
|------------------|--------------------|--------------------|
| 1                | 17.6               | 38                 |
| 2                | 6.6                | 18                 |

### Analysis

The results show that adding a second agent significantly reduces student waiting times. The average waiting time decreased by 62.5%, while the longest waiting time decreased from 38 minutes to 18 minutes. This demonstrates how additional staffing can improve the efficiency of a university help desk.

### Running the Simulation

From the root directory of the repository, compile and run the program:

```bash
clang++ -std=c++14 src/main.cpp -o helpdesk
./helpdesk
```

Enter the following commands when prompted:

```text
simulate
data/tickets.csv
```

The program displays the average and longest waiting times for both staffing scenarios.


## Project Progress

- [x] M1 – Data structures
- [x] M2 – Commands
- [ ] M3 – Undo and file handling
- [ ] M4 – Simulation and final documentation
