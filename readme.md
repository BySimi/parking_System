# Smart Parking Management System (C++)

## Overview

The Smart Parking Management System is a console-based C++ application designed to efficiently manage parking slots in environments such as malls, offices, and airports.
It demonstrates the practical use of **data structures, OOP principles, templates, and exception handling** in a real-world scenario.

---

## Objectives

* Automate vehicle entry and exit
* Allocate parking slots based on vehicle size
* Maintain real-time parking records
* Calculate parking fees based on duration
* Handle exceptional scenarios effectively

---

## Key Features

###  Vehicle Management

* Supports three vehicle types:

  * Bike (Small)
  * Car (Medium)
  * Truck (Large)
* Dynamic tracking using a **Linked List**

---

###  Parking Slot Allocation

* Slots categorized by size (Small, Medium, Large)
* Vehicles are assigned slots based on compatibility
* Real-time slot availability tracking

---

###  Billing System

* Entry time recorded automatically
* Exit time calculated on vehicle departure
* Billing based on duration (₹2 per minute)

---

###  Data Structures Used

| Data Structure | Purpose                                     |
| -------------- | ------------------------------------------- |
| Linked List    | Maintain active parked vehicles             |
| Queue (STL)    | Handle waiting vehicles when slots are full |
| Stack (STL)    | Store recent vehicle exits                  |
| Vector (STL)   | Manage slots and tickets                    |

---

###  Templates (Generic Programming)

* Generic sorting and searching functions:

  * `sortRecords()` → Sort vehicle records
  * `searchRecord()` → Search for specific entries

---

###  Exception Handling

Custom exceptions implemented using inheritance:

* `NoSlot` → Triggered when parking is full
* `InvalidTicket` → Triggered for incorrect ticket ID
* `Overstay` → Triggered when parking duration exceeds limit

✔ Uses try-catch blocks
✔ Demonstrates exception hierarchy

---

##  System Workflow

1. User selects an action (Park / Exit / Display)
2. Vehicle is assigned a suitable slot
3. Ticket is generated with unique ID
4. On exit:

   * Bill is calculated
   * Slot is freed
   * Waiting queue is processed automatically

---

##  Menu Options

```
1. Park Vehicle
2. Exit Vehicle
3. Show Slots
4. Show Active Vehicles
5. Show Recent Exits
6. Sort Vehicle Records
7. Exit
```

---

##  Technologies Used

* Language: C++
* Concepts:

  * Object-Oriented Programming (OOP)
  * STL (Queue, Stack, Vector)
  * Templates
  * Exception Handling
  * Dynamic Memory Management

---

##  How to Run

1. Compile the program:

```
g++ parking_system.cpp -o parking
```

2. Run the executable:

```
./parking
```

---

##  Assumptions

* Each slot holds only one vehicle
* Billing rate is fixed at ₹2 per minute
* Overstay is triggered for high billing (₹100+)
* Limited number of slots (can be extended)

---


## 👨‍💻 Author

Gursimar Kaur

---

## 📎 Conclusion

This project demonstrates how core computer science concepts can be applied to build a  structured, efficient, and scalable parking management system. It highlights the importance of integrating data structures with real-world logic rather than using them in isolation.
