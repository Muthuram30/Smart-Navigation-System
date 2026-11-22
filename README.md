# 🚀 Smart Campus Navigation System

![C](https://img.shields.io/badge/C-375A9E?logo=c&logoColor=white) ![Graph Algorithms](https://img.shields.io/badge/Graph%20Algorithms-596A8F)

A graph-based navigation system designed to help students efficiently move across a campus using intelligent routing algorithms.

---

## 📌 Overview

Navigating a campus with multiple buildings, crowded areas, and dynamic conditions can be challenging.
This project models a campus as a graph and applies classic algorithms like **Dijkstra** and **BFS**, along with a **crowd-aware optimization approach**, to provide optimal routes.

---

## 🎯 Key Features

* 🔹 **Shortest Path (Dijkstra)**

  * Finds the minimum distance between two locations.

* 🔹 **Fewest Stops (BFS)**

  * Minimizes intermediate nodes for simpler navigation.

* 🔹 **Crowd-Aware Routing**

  * Adjusts path based on real-time congestion using weighted edges.

* 🔹 **Road Block Detection**

  * Dynamically removes blocked paths and reroutes automatically.

---

## 🧠 Algorithms Used

### 1. Dijkstra's Algorithm

* Greedy approach using priority queue
* Minimizes total distance
* Best for fastest route

### 2. Breadth-First Search (BFS)

* Level-by-level traversal
* Ignores weights
* Best for minimum stops

### 3. Crowd-Aware Dijkstra

* Modified weights:

  ```
  Effective Weight = Distance × Crowd Factor
  ```
* Avoids congested areas

---

## 🗺️ Graph Model

* **17 Nodes** → Campus locations
* **Edges** → Roads between locations
* **Weights** → Distance + crowd factor
* Supports alternate paths and dynamic updates

---

## ⚙️ How It Works

1. User selects:

   * Source node
   * Destination node
   * Routing mode

2. Graph is constructed with weights

3. Selected algorithm runs:

   * Dijkstra / BFS

4. Path is reconstructed

5. Output includes:

   * Path sequence
   * Total distance
   * Algorithm used
   * Crowd status

---

## 📊 Sample Output

```
Source: GATE
Destination: CANTEEN

Path:
GATE → AUDITORIUM → MAIN_BLOCK → LIBRARY → CANTEEN

Total Distance: 21 units
Algorithm Used: Dijkstra
```

---

## 💡 Advantages

* Real-time decision making
* Multiple routing strategies
* Scalable architecture
* Handles congestion intelligently
* Fault-tolerant (handles road blocks)

---

## 🔮 Future Enhancements

* 📱 Mobile App Integration
* 📍 GPS-based live navigation
* 🧭 AR-based directional guidance
* 📡 IoT-based real-time crowd detection

---

## 🛠️ Tech Stack

* C Programming
* Graph Data Structures
* Algorithm Design (Dijkstra, BFS)

---

## 📂 Project Structure

```
Smart-Navigation-System/
│── dsa.c
│── README.md
│── SmartCampusNavigation.pptx
```

---

## 👨‍💻 Author

**Muthuram**
🔗 GitHub: https://github.com/Muthuram30

---
