# 🗺️ ADS Praktikum 4 – Graphenalgorithmen

Implementierung klassischer **Graphenalgorithmen** in C++ im Rahmen des Moduls *Algorithmen und Datenstrukturen* an der FH Aachen.

##  Thema

Graphen modellieren Netzwerke — Straßen, Internet, soziale Netzwerke. Dieses Praktikum implementiert die wichtigsten Graphenalgorithmen: kürzeste Wege, minimale Spannbäume und Graphensuche.

## Implementierte Algorithmen

| Algorithmus | Beschreibung | Komplexität |
|---|---|---|
| **Dijkstra** | Kürzester Weg in gewichtetem Graphen | O((V+E) log V) |
| **Prim MST** | Minimaler Spannbaum | O(E log V) |
| **Kruskal MST** | Minimaler Spannbaum (kantenbasiert) | O(E log E) |
| **DFS** | Tiefensuche | O(V+E) |
| **BFS** | Breitensuche | O(V+E) |

## Technologien & Konzepte

- C++17
- Gewichtete gerichtete & ungerichtete Graphen
- Priority Queue (Min-Heap)
- Adjazenzlisten-Darstellung
- OOP mit Header/Source Trennung
- Unit-Testing mit Catch2

##  Projektstruktur

```
ADS-Praktikum4-Graphen/
├── EdgeWeightedGraph.h/cpp     → Ungerichteter gewichteter Graph
├── EdgeWeightedDigraph.h/cpp   → Gerichteter gewichteter Graph
├── DijkstraSP.h/cpp            → Dijkstra Algorithmus
├── PrimMST.h/cpp               → Prim Minimaler Spannbaum
├── KruskalMST.h/cpp            → Kruskal Minimaler Spannbaum
├── Graphsearch.h               → DFS & BFS Algorithmen
├── PriorityQueue.h             → Min-Heap Implementierung
├── GraphTest.cpp               → Unit-Tests (Catch2)
├── main.cpp                    → Hauptprogramm mit Menü
├── graph1.txt / graph2.txt / graph3.txt  → Testgraphen
└── catch.h                     → Catch2 Test-Framework
```

## Kompilieren & Ausführen

```bash
g++ -std=c++17 -o graph main.cpp EdgeWeightedGraph.cpp EdgeWeightedDigraph.cpp DijkstraSP.cpp PrimMST.cpp KruskalMST.cpp GraphTest.cpp
./graph
```

##  Modul

**Algorithmen und Datenstrukturen (ADS)**  
Fachhochschule Aachen – Wirtschaftsinformatik

##  Autor

**Landry Channel Kamgang Fogang**
