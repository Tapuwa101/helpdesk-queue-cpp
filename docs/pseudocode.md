# M1 and M2 pseudocode

## Queue (circular array)
```
ENQUEUE(ticket)
    if count = capacity return false
    items[(front + count) mod capacity] ← ticket
    count ← count + 1
    return true

DEQUEUE()
    if count = 0 return failure
    ticket ← items[front]
    front ← (front + 1) mod capacity
    count ← count - 1
    return ticket

REMOVE(pos)
    if pos is invalid return failure
    if pos = 0 return DEQUEUE()
    ticket ← AT(pos)
    for i ← pos to count - 2
        AT(i) ← AT(i + 1)
    count ← count - 1
    return ticket

INSERT(pos, ticket)
    if full or pos is invalid return false
    for i ← count down to pos + 1
        AT(i) ← AT(i - 1)
    AT(pos) ← ticket
    count ← count + 1
    return true
```
AT(i) uses (front + i) mod capacity. INSERT is provided for M3.

## Stack (linked nodes)
```
PUSH(action)
    newNode ← new node containing action
    newNode.next ← top
    top ← newNode

POP()
    if top = null return failure
    old ← top
    action ← old.action
    top ← old.next
    delete old
    return action
```

## Commands
```
ADD(name, category, minutes)
    validate input and capacity
    ticket ← (nextId, name, category, minutes)
    ENQUEUE(ticket)
    PUSH(add action with ticket, position and previous nextId)
    nextId ← nextId + 1

SERVE()
    ticket ← DEQUEUE()
    if successful
        append ticket to served list
        PUSH(serve action with ticket and position 0)

PRINT()
    for i ← 0 to count - 1
        print AT(i)
    print sum of all ticket minutes

SEARCH(id or name)
    for i ← 0 to count - 1
        if ticket matches
            print position i + 1 and sum of minutes before i
    if no match print not found

CANCEL(id)
    find position of ticket with id
    if found
        ticket ← REMOVE(position)
        PUSH(cancel action with ticket and original position)
```
Enqueue, dequeue, push and pop: O(1) in number of tickets. Remove, insert, print, ID search and cancellation: O(n). Name search: O(n²) worst case because wait is recalculated for each match.
