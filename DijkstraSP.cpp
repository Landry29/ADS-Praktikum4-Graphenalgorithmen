#include <assert.h>
#include "DijkstraSP.h"

using namespace std;

/**
 * Füge eine Kante mit minimalen Kosten hinzu, die von einem
 * Baumknoten zu einem Nicht-Baumknoten verläuft und deren
 * Ziel w dem Startknoten s am nächsten ist.
 *
 * \param[in]  G		Kantengewichteter-Digraph
 * \param[in]  v		Zielknoten
 */
void DijkstraSP::relax(EdgeWeightedDigraph G, int v)
{
	/*
	 * TODO
	 */
	for (DirectedEdge edge : G[v])
	{
		int w = edge.to();  // Hole den Zielknoten der Kante 'edge'

		// Überprüfe, ob der Weg von 'v' zu 'w' über 'edge' kürzer ist als der aktuell bekannte Weg zu 'w'
		if (distToVect[w] > distToVect[v] + edge.weight())
		{
			distToVect[w] = distToVect[v] + edge.weight();  // Aktualisiere die Distanz zu 'w' mit dem kürzeren Weg
			edgeTo[w] = edge;  // Setze die Kante 'edge' als Vorgängerkante von 'w'

			if (pq.contains(w))  // Überprüfe, ob der Knoten 'w' bereits in der Prioritätswarteschlange enthalten ist
			{
				pq.change(w, distToVect[w]);  // Ändere die Priorität (Distanzwert) des Knotens 'w' in der Warteschlange
			}
			else
			{
				pq.push(w, distToVect[w]);  // Füge den Knoten 'w' mit seiner neuen Priorität (Distanzwert) zur Warteschlange hinzu
			}
		}
	}

}

/**
 * Fuert den Dijkstra Algorithmus von s, im Graph G aus.
 *
 * \param[in]  G		Kantengewichteter-Digraph
 * \param[in]  s		Startknoten
 */
DijkstraSP::DijkstraSP(EdgeWeightedDigraph G, int s)
{
	/*
	 * TODO
	 */

	distToVect.assign(G.getV(), INFINITY);  // Initialisiere den Vektor 'distToVect' mit -1 für alle Knoten
	distToVect[s] = 0.0;  // Setze die Distanz zum Startknoten 's' auf 0.0
	pq.push(s, 0.0);  // Füge den Startknoten 's' mit einer Priorität von 0.0 zur Prioritätswarteschlange 'pq' hinzu

	while (!pq.empty())
	{
		int minknoten = pq.top().value;  // Hole den Knoten mit der geringsten Priorität (kleinste Distanz) aus der Warteschlange
		pq.pop();  // Entferne den Knoten aus der Warteschlange
		relax(G, minknoten);  // Aktualisiere die Distanzwerte der benachbarten Knoten durch die Relaxation
	}
}

/**
 * Gibt die Distanz von s zum Knoten v zurueck
 *
 * \param[in]  v		Zielknoten
 * \return Summe der Gewichte auf dem Pfad zu v
 */
double DijkstraSP::distTo(int v) const
{
	/*
	 * TODO
	 */

	return distToVect[v];
}

/**
 * Gibt zurueck ob es einen Pfad zu v von s aus gibt
 *
 * \param[in]  v		Zielknoten
 * \return true, wenn es einen Pfad von s nach v gibt, sonst false
 */
bool DijkstraSP::hasPathTo(int v) const
{
	/*
	 * TODO
	 */

	return distToVect[v] != -1;
}

/**
 * Gibt den Pfad von s nach v als Vektor zurueck
 *
 * \param[in]  v		Zielknoten
 * \return Vektor mit allen Kanten des Pfades von s nach v
 */
vector<DirectedEdge> DijkstraSP::pathTo(int v) 
{
	/*
	 * TODO
	 */

	vector<DirectedEdge> weg;  // Erstelle einen Vektor 'weg' zur Speicherung des Wegs
	int ptr = v; 
	// Durchlaufe den Weg rückwärts, indem du den Vorgänger jedes Knotens verfolgst
	while (distToVect[ptr] > 0.0)
	{
		weg.push_back(edgeTo[ptr]);  // Füge die Kante zum Vektor 'weg' hinzu
		ptr = edgeTo[ptr].from();  // Aktualisiere den Zeiger auf den Vorgängerknoten
	}

	int size = weg.size();
	// Vertausche die Reihenfolge der Kanten im Vektor 'weg', um den Weg in der richtigen Reihenfolge zu erhalten
	for (int i = 0; i < size/2; i++)
	{
		DirectedEdge temp = weg[i];
		weg[i] = weg[size - i - 1];
		weg[size - i - 1] = temp;
	}
	return weg;  // Gib den Vektor 'weg' zurück, der den Weg enthält

}