#pragma once
#include "EdgeWeightedDigraph.h"
#include "EdgeWeightedGraph.h"
#include <iostream>
namespace Graphsearch
{
	/**
		* Fuehrt eine rekursive Tiefensuche im Graphen G,
		* ab dem Knoten v aus und markiert alle besuchten
		* Knoten in marked.
		* Alle besuchten Knoten werden ausgegeben.
		*
		* \param[in]	 G			Graph
		* \param[in]	 v			Startknoten
		* \param[in/out] marked		Bereits besuchte Knoten
		* \param[in/out] edgeTo		Vektor mit dem Nachfolgeknoten zu jedem Knoten
		* \param[in/out] count      Aktuell gearbeitet zusammenhaengende Graph
		* \psrsm[in/out] id			Zu welchem Graph ist die Knoten Zusammenhaengend
		*/
	void DFS_recursive(const EdgeWeightedGraph& G, int v, std::vector<bool>& marked, std::vector<int>& edgeTo)
	{
		/*
		 * TODO
		 */
		// Überprüfen, ob der Wert von v ungleich 0 ist
		if (v != 0)
		{
			std::cout << " -> " << v;
		}

		// Markiere den Knoten v als besucht
		marked[v] = true;

		// Iteriere über die benachbarten Kanten von Knoten v
		for (Edge w : G.getAdj(v))
		{
			// Überprüfe, ob der gegenüberliegende Knoten von w nicht markiert ist
			if (marked[w.other(v)] == false)
			{
				// Setze die Kante edgeTo vom gegenüberliegenden Knoten auf v
				edgeTo[w.other(v)] = v;
				
				// Führe eine rekursive Tiefensuche für den gegenüberliegenden Knoten von w aus
				DFS_recursive(G, w.other(v), marked, edgeTo);
			}
		}
	}
	/**
		* Fuehrt eine rekursive Tiefensuche im Graphen g, ab dem Knoten v aus.
		* Alle besuchten Knoten werden ausgegeben.
		* Starterfunktion zu DFS_recursive(EdgeWeigtedGraph, int, std::vector<bool>, std::vector<int>)
		*
		* \param[in]  G			Graph
		* \param[out] marked	Bereits besuchte Knoten
		* \param[out] edgeTo	Vektor mit dem Nachfolgeknoten zu jedem Knoten
		* \param[in]  v			Startknoten
		* \return	  true		Graph ist zusammenhaengend
		*			  false		Graph ist nicht zusammenhaengend
		*/
	bool DFS(const EdgeWeightedGraph& G, int v, std::vector<bool>& marked, std::vector<int>& edgeTo) {
		/*
		 * TODO
		 */
		bool zusam = true;  // Eine Variable, um den Zusammenhang des Graphen zu verfolgen
		
		edgeTo.assign(G.getV(), -1);  // Erstelle einen Vektor 'edgeTo' mit der Größe des Graphen G und initialisiere alle Elemente mit -1
		marked.assign(G.getV(), false);  // Erstelle einen Vektor 'marked' mit der Größe des Graphen G und initialisiere alle Elemente mit false

		DFS_recursive(G, v, marked, edgeTo);  // Führe eine rekursive Tiefensuche auf dem Graphen G aus, beginnend vom Knoten v

		// Überprüfe, ob alle Knoten außer dem Startknoten mit einer ID markiert wurden
		for (int i = 0; i < G.getV(); i++)
		{
			if (marked[i] != true)
			{
				zusam = false;  // Wenn eine ID ungleich 0 ist, bedeutet das, dass der Graph nicht zusammenhängend ist
			}
		}
		return zusam;  // Gebe den Wert von 'zusam' zurück, der angibt, ob der Graph zusammenhängend ist oder nicht
	}
	/**
		* Fuehrt eine iterative Breitensuche im Graphen g, ab dem Knoten v aus.
		* Alle besuchten Knoten werden ausgegeben.
		*
		* \param[in]  G			Graph
		* \param[in]  v			Startknoten
		* \param[out] marked	Gibt an welche Knoten besucht wurden bei der Suche
		* \param[out] edgeTo	Gibt den Nachfolgerknoten eines Knoten an
		* \return	  true		Graph ist zusammenhaengend
		*			  false		Graph ist nicht zusammenhaengend
		*/
	bool BFS(const EdgeWeightedGraph& G, int v, std::vector<bool>& marked, std::vector<int>& edgeTo) {
		/*
		 * TODO:
		 */
		// Erstelle eine Warteschlange (Queue) und füge den Startknoten v hinzu
		std::queue<int> q;
		q.push(v);

		bool zusam = true;  // Eine Variable, um den Zusammenhang des Graphen zu verfolgen
		edgeTo.assign(G.getV(), -1);  // Erstelle einen Vektor 'edgeTo' mit der Größe des Graphen G und initialisiere alle Elemente mit -1
		marked.assign(G.getV(), false);  // Erstelle einen Vektor 'marked' mit der Größe des Graphen G und initialisiere alle Elemente mit false

		// Führe eine iterative Breitensuche (BFS) durch
		while (!q.empty())
		{
			int x = q.front();
			q.pop();
			
			if (marked[x] == true)
			{
				continue;  // Falls der Knoten x bereits markiert ist, gehe zum nächsten Schleifendurchlauf
			}

			if (x != v)
			{
				std::cout << " -> " << x;  // Gib den Knoten x aus, falls er nicht der Startknoten ist
			}

			marked[x] = true;  // Markiere den Knoten x als besucht

			// Durchlaufe alle benachbarten Kanten von Knoten x
			for (Edge w : G[x])
			{
				if (marked[w.other(x)] == false)
				{
					if (edgeTo[w.other(x)] == -1)
					{
						edgeTo[w.other(x)] = x;  // Weise der Kante edgeTo den Wert von x zu
					}
					q.push(w.other(x));  // Füge den gegenüberliegenden Knoten der aktuellen Kante zur Warteschlange hinzu
				}
			}
		}

		// Überprüfe, ob alle Knoten markiert wurden
		for (int i = 0; i < G.getV(); i++)
		{
			if (marked[i] == false)
			{
				zusam = false;  // Wenn ein Knoten nicht markiert wurde, bedeutet das, dass der Graph nicht zusammenhängend ist
				break;  // Beende die Schleife vorzeitig
			}
		}
		return zusam;  // Gebe den Wert von 'zusam' zurück, der angibt, ob der Graph zusammenhängend ist oder nicht
	}
}