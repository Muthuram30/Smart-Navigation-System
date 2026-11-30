# Smart Campus Navigation System

A C command-line program that finds routes through a fixed graph of 17 campus locations.

| Mode | How route cost is calculated |
| --- | --- |
| Shortest path | Sum of road distances |
| Crowd-weighted path | Sum of road distances multiplied by the crowd factor of each destination node, truncated to an integer for each road |
| Simulated road block | Sum of road distances after excluding a selected road in both directions |

All three modes use Dijkstra's algorithm. The program scans an adjacency matrix to find the next node and follows predecessor links to print the route. Crowd factors are fixed examples, and you choose the blocked road when simulating a closure.

## Build and use

```sh
cc -std=c11 -Wall -Wextra -pedantic campus_navigation.c -o campus_navigation
./campus_navigation
```

Choose a routing mode, then enter the source and destination indexes shown in the menu. In road block mode, enter the two endpoints of a road to exclude. The output shows the route and its total cost. In shortest path and road block modes, this cost is the distance in graph units.

## Files

- [campus_navigation.c](campus_navigation.c) contains the graph, routing logic and terminal interface.
- [LICENSE](LICENSE) contains the MIT license.
