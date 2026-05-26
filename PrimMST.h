#pragma once
#include <vector>
#include <queue>
#include <iostream>
#include "EdgeWeightedGraph.h"
using namespace std;
class PrimMST
{
private:
	std::vector<bool> marked;	// MST-Knoten
	std::vector<Edge> mst;		// MST-Kanten
	/*
	 * PriorityQueue die alle Kanten speichert und mit pq.top()
	 * die Kante mit dem kleinsten Gewicht zurueck gibt.
	 */
	std::priority_queue<Edge, std::vector<Edge>, std::greater<Edge>> pq;	// Prioritätswarteschlange zur Auswahl der Kante mit dem kleinsten Gewicht
public:
	PrimMST() {}
	PrimMST(EdgeWeightedGraph G, int s); // Konstruktor, der den MST mit dem Prim-Algorithmus berechnet, beginnend bei Startknoten s
	void visit(EdgeWeightedGraph G, int v); // Hilfsfunktion, die Knoten v markiert und alle angrenzenden Kanten zur pq hinzufügt
	std::vector<Edge> edges() const; // Gibt alle Kanten des MST zurück
	double weight() const; // Gibt die Summe aller Gewichte im MST zurück
};

