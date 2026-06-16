# 🚖 Real-Time Ride Matching Engine (V1)

A C++ implementation of a ride dispatch simulation that matches riders with the most suitable driver based on travel time.

The project models a city as a weighted graph, computes shortest travel paths using Dijkstra's Algorithm, ranks drivers by ETA using a Min Heap, and supports automatic ride reassignment when a driver cancels.

---

## 🎯 Objective

The goal of this project is to demonstrate how Data Structures and Algorithms can be applied to solve real-world dispatch and routing problems.

Instead of assigning drivers randomly, the system finds the driver with the minimum estimated arrival time (ETA) and automatically handles cancellations.

---

## ✨ Features

* Graph-based city road network
* Shortest path calculation using Dijkstra's Algorithm
* Driver ranking using a Min Heap (Priority Queue)
* Automatic driver assignment
* Dynamic ride reassignment after cancellation
* Object-Oriented implementation in C++

---

## 🧠 Data Structures & Algorithms Used

| Concept              | Purpose                           |
| -------------------- | --------------------------------- |
| Graph                | Represents locations and roads    |
| Adjacency List       | Efficient graph storage           |
| Dijkstra's Algorithm | Calculates shortest travel times  |
| Min Heap             | Ranks drivers according to ETA    |
| Greedy Selection     | Chooses the best available driver |

---

## ⚙️ How It Works

```text
Rider Request
      │
      ▼
Run Dijkstra
      │
      ▼
Calculate ETA for Drivers
      │
      ▼
Rank Drivers Using Min Heap
      │
      ▼
Assign Best Driver
      │
      ▼
Driver Cancellation?
      │
      ▼
Assign Next Best Driver
```

---

## 🏗️ Example City Network

```text
Airport -------- Mall
   |               |
   |               |
Railway Station   Hospital
   |               |
   |               |
University ---- Tech Park
```

Each road has an associated travel cost (time), and the shortest route is computed dynamically.

---

## 🚀 Sample Output

```text
ACTIVE DRIVERS

Driver 101 -> Airport
Driver 102 -> Hospital
Driver 103 -> Mall
Driver 104 -> Railway Station

Enter Rider Pickup Location ID : 2

MATCHING DRIVERS...

Driver 103 | ETA = 3 mins
Driver 102 | ETA = 5 mins
Driver 101 | ETA = 7 mins
Driver 104 | ETA = 9 mins

ASSIGNED DRIVER : 103
```

### Driver Cancellation

```text
Driver 103 cancelled.

Reassigning ride...

NEW DRIVER : 102
NEW ETA : 5 mins
```

---

## 📊 Time Complexity

| Operation            | Complexity       |
| -------------------- | ---------------- |
| Dijkstra's Algorithm | O((V + E) log V) |
| Driver Ranking       | O(N log N)       |
| Driver Assignment    | O(1)             |
| Driver Reassignment  | O(1)             |

Where:

* V = Number of locations
* E = Number of roads
* N = Number of active drivers

---

## 🛠️ Tech Stack

* C++
* STL
* Graphs
* Priority Queue (Min Heap)
* Dijkstra's Algorithm
* Object-Oriented Programming

---

## 📚 What I Learned

* Graph representation using adjacency lists
* Shortest-path computation with Dijkstra's Algorithm
* Priority-based scheduling using heaps
* Real-world applications of Data Structures and Algorithms
* Object-Oriented system design in C++

---

## 📌 Version

Current Version: **V1 (MVP)**

Implemented:

* Driver matching
* ETA calculation
* Driver ranking
* Ride reassignment after cancellation

Next versions will focus on improved interactivity and visualization.
