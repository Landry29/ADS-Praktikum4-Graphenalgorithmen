#include "PrimMST.h"

using namespace std;

/**
 * Erstellt einen MST zum Graph G mit dem Prim Algorithmus
 *
 * \param[in]  G		Kantengewichteter-Graph
 * \param[in]  s		Startknoten
 */
PrimMST::PrimMST(EdgeWeightedGraph G, int s)
{
	/*
	 * TODO
	 */

	// Initialisiert den marked-Vektor mit der Anzahl der Knoten des Graphen, alle Werte auf false gesetzt
	this->marked.assign(G.getV(), false);

	// Beginnen beim Startknoten
	this->visit(G, s);

	// Solange die Prioritätswarteschlange nicht leer ist
	while (!this->pq.empty())
	{
		// Nimm die Kante mit dem kleinsten Gewicht aus der Warteschlange
		Edge edg = pq.top();
		pq.pop();

		int v = edg.either(); // Ein Endknoten der Kante
		int w = edg.other(v); // Der andere Endknoten der Kante

		// Wenn beide Endknoten der Kante bereits markiert sind, überspringen wir diese Kante
		if (this->marked[v] && this->marked[w])
		{
			continue;
		}

		// Füge die Kante zum MST hinzu
		mst.push_back(edg);

		// Markiere und besuche den nicht markierten Knoten
		if (!this->marked[v])
		{
			visit(G, v);
		}

		if (!this->marked[w])
		{
			visit(G, w);
		}
	}
}

/**
 * Markiert Knoten v im Graph G als markiert und fuegt alle Nachbarn zur pq hinzu
 *
 * \param[in]  G		Kantengewichteter-Graph
 * \param[in]  v		Knoten im Graph G
 */
void PrimMST::visit(EdgeWeightedGraph G, int v)
{
	/*
	 * TODO
	 */

// Markiere Knoten v als besucht
	this->marked[v] = true;

	// Erhalte alle Kanten, die von Knoten v ausgehen
	vector<Edge> edges = G[v];


// Füge alle Kanten, die zu noch nicht markierten Knoten führen, zur Prioritätswarteschlange hinzu
	for (int i = 0; i < edges.size(); i++)
	{
		if (!marked[edges[i].other(v)])
		{
			pq.push(edges[i]);
		}
	}

}

/**
 * Gibt alle Kanten vom MST zurueck
 *
 * \return Vektor mit Kanten des MST
 */
vector<Edge> PrimMST::edges() const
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
double PrimMST::weight() const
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