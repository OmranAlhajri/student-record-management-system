# Student Record Management System
 
A menu-driven C++ program that manages student records using a **doubly linked list**, with a **stack** to undo deletions and a **queue** for new admissions.
 
## Features
 
- Add a student at the beginning, end or a chosen position
- Delete the first student, the last student or by ID
- Search and update records
- Display forward and backward
- Count, reverse and sort by GPA
- Undo the last deletion (stack)
- Admit applicants in the order they applied (queue)
 
## How to run
 
```bash
g++ -std=c++11 student_management.cpp -o sms
./sms
```
 
On Windows, run `sms` instead of `./sms`.
 
## Code explanation
 
### Basics
 
`struct Student` is one node. It holds `id`, `name`, `age`, `department` and `gpa`, plus two pointers: `prev` (the student before) and `next` (the student after).
 
### Helper functions
 
| Function | What it does |
|---|---|
| `readNumber(msg)` | Reads a number and asks again if the input is not a number |
| `readGPA()` | Reads a GPA from 0 to 4 |
| `readText(msg)` | Reads a whole line, so spaces work |
| `createStudent(id)` | Creates a node with `new`, fills it and returns it |
| `show(s)` | Prints one student |
 
### `DoublyLinkedList`
 
`head` points to the first student and `tail` to the last.
 
| Function | What it does |
|---|---|
| `search(id)` | Walks the list until the ID matches, or returns `NULL` |
| `count()` | Counts the nodes |
| `addBeginning(s)` | Links `s` before `head`, then moves `head` to it |
| `addEnd(s)` | Links `s` after `tail`, then moves `tail` to it |
| `addPosition(s, pos)` | Walks to `pos` and links `s` there |
| `remove(s)` | Makes the neighbors skip over `s` without deleting it |
| `displayForward()` | Prints from `head` using `next` |
| `displayBackward()` | Prints from `tail` using `prev` |
| `reverse()` | Swaps `prev` and `next` in every node, then `head` and `tail` |
| `sortByGPA()` | Compares each node with the later ones and swaps their data, highest GPA first |
 
### `Stack` (last in, first out)
 
Holds deleted students.
 
| Function | What it does |
|---|---|
| `push(s)` | Puts `s` on top |
| `pop()` | Removes and returns the top student |
| `display()` | Prints from top to bottom |
 
### `Queue` (first in, first out)
 
Holds applicants waiting for admission.
 
| Function | What it does |
|---|---|
| `enqueue(s)` | Adds `s` at the rear |
| `dequeue()` | Removes and returns the front student |
| `exists(id)` | Checks whether an ID is already waiting |
| `display()` | Prints from front to rear with the number waiting |
 
### Destructors (`~`)
 
`~DoublyLinkedList()`, `~Stack()` and `~Queue()` run automatically when the program ends. They `delete` the remaining nodes to free memory.
 
### `main()`
 
Creates the list, stack and queue, then repeats the menu until you choose 18.
 
| Choice | Action |
|---|---|
| 1–3 | Add a student (duplicate IDs are refused) |
| 4–6 | Delete a student and push it on the stack |
| 7–8 | Search or update |
| 9–10 | Display forward or backward |
| 11 | Show the count, first and last student |
| 12 | Reverse the list |
| 13–14 | Undo the last delete, or view the stack |
| 15–17 | Add an applicant, admit one, or view the queue |
| 18 | Exit |
| 19 | Sort by GPA |

https://drive.google.com/file/d/1Xk3WJ6gdH8ow5YdVVmcYxRgsimS-fGpq/view?usp=drivesdk
