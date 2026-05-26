#include "KruskalMST.h"

using namespace std;

/**
 * Erstellt einen MST zum Graph G mit dem Kruskal Algorithmus
 *
 * \param[in]  G		Kantengewichteter-Graph
 */
KruskalMST::KruskalMST(EdgeWeightedGraph G)
{
	/*
	 * TODO
	 */

	this->treeID.assign(G.getV(), -1);  // Erstelle einen Vektor 'treeID' mit der Größe des Graphen G und initialisiere alle Elemente mit -1
	priority_queue<Edge, vector<Edge>, greater<Edge>> pq;  // Erstelle eine Prioritätswarteschlange (Min-Heap) von Kanten 'pq', um die Kanten des Graphen zu speichern
	vector<Edge> edges = G.edges();  // Erhalte alle Kanten des Graphen G

	// Füge alle Kanten in die Prioritätswarteschlange 'pq' ein
	for (int i = 0; i < edges.size(); i++)
	{
		pq.push(edges[i]);
	}

	// Weise jedem Knoten anfangs seine eigene Baum-ID zu
	for (int i = 0; i < G.getV(); i++)
	{
		treeID[i] = i;
	}

	// Führe den Algorithmus zur Konstruktion des Minimalen Spannbaums (Minimum Spanning Tree, MST) aus
	while (!pq.empty())
	{
		Edge edg = pq.top();  // Wähle die kleinste Kante aus der Prioritätswarteschlange 'pq'
		pq.pop();

		int v = edg.either();  // Hole einen Endpunkt der Kante
		int w = edg.other(v);  // Hole den anderen Endpunkt der Kante

		if (treeID[v] != treeID[w])  // Überprüfe, ob die Endpunkte v und w in verschiedenen Bäumen sind
		{
			mst.push_back(edg);  // Füge die Kante zum minimalen Spannbaum 'mst' hinzu
			int treeid_w = treeID[w];
			
			// Aktualisiere die Baum-IDs aller Knoten im Baum 'treeid_w', um dem Baum 'treeID[v]' beizutreten
			for (int i = 0; i < G.getV(); i++)
			{
				if (treeID[i] == treeid_w)
				{
					treeID[i] = treeID[v];
				}
			}
		}
	}

}

/**
 * Gibt alle Kanten vom MST zurueck
 *
 * \return Vektor mit Kanten des MST
 */
vector<Edge> KruskalMST::edges() const
{
	/*
	 * TODO
	 */

	return this->mst;
}

/**
 * Gibt die Summe aller Gewichte im MST zurueck
 *
 * \return Summe der Gewichte im MST
 */
double KruskalMST::weight() const
{
	/*
	 * TODO
	 */

	double sum = 0.0;
	for (int i = 0; i < mst.size(); i++)
	{
		sum += mst[i].weight();
	}

	return sum;
}