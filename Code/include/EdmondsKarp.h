//
// Created by roger on 27/03/2026.
//

#ifndef DA2026_PRJ1_T07_G01_EDMONDSKARP_H
#define DA2026_PRJ1_T07_G01_EDMONDSKARP_H

#include "../data_structures/Graph.h"

/**
 * @brief Tests the given vertex 'w' and visits it if conditions are met.
 * @param q The BFS queue.
 * @param e The edge being traversed.
 * @param w The destination vertex to test.
 * @param residual The residual capacity of the edge.
 */
template <class T>
void testAndVisit(std::queue< Vertex<T>*> &q, Edge<T> *e, Vertex<T> *w, double residual) {
    if (! w->isVisited() && residual > 0) {
        w->setVisited(true);
        w->setPath(e);
        q.push(w);
    }
}

/**
 * @brief Finds an augmenting path using Breadth-First Search (BFS).
 * @param g Pointer to the flow network graph.
 * @param s Pointer to the source vertex.
 * @param t Pointer to the target (sink) vertex.
 * @return True if a valid augmenting path is found, False otherwise.
 * @complexity O(V + E), standard BFS complexity where V is the number of vertices and E is the number of edges.
 */
template <class T>
bool findAugmentingPath(Graph<T> *g, Vertex<T> *s, Vertex<T> *t) {
    for(auto v : g->getVertexSet()) {
        v->setVisited(false);
    }

    std::queue<Vertex<T> *> q;
    q.push(s);
    s->setVisited(true);

    while (!q.empty()) {
        Vertex<T> *v = q.front();
        q.pop();

        if (v == t)
            return true;

        for (auto e : v->getAdj()) {
            Vertex<T> *w = e->getDest();
            double residual = e->getWeight() - e->getFlow();
            testAndVisit(q, e, w, residual);
        }

        for (auto e : v->getIncoming()) {
            Vertex<T> *w = e->getOrig();
            double residual = e->getFlow();
            testAndVisit(q, e, w, residual);
        }
    }

    return t->isVisited();
}

/**
 * @brief Finds the minimum residual capacity along the augmenting path.
 * @param s Pointer to the source vertex.
 * @param t Pointer to the target (sink) vertex.
 * @return The minimum residual capacity found in the path.
 */
template <class T>
double findMinResidualAlongPath(Vertex<T> *s, Vertex<T> *t) {
    double f = INF;

    Vertex<T> *v = t;
    while (s != v) {
        Edge<T> *e = v->getPath();

        if (e->getDest() == v) {
            double residual = e->getWeight() - e->getFlow();
            f = std::min(f, residual);
            v = e->getOrig();
        }
        else {
            double residual = e->getFlow();
            f = std::min(f, residual);
            v = e->getDest();
        }
    }

    return f;
}

/**
 * @brief Augments flow along the augmenting path with the given flow value.
 * @param s Pointer to the source vertex.
 * @param t Pointer to the target (sink) vertex.
 * @param f The flow value to augment.
 */
template <class T>
void augmentFlowAlongPath(Vertex<T> *s, Vertex<T> *t, double f) {

    Vertex<T> *v = t;
    while (s != v) {
        Edge<T> *e = v->getPath();

        if (e->getDest() == v) {
            e->setFlow(e->getFlow() + f);
            v = e->getOrig();
        }
        else {
            e->setFlow(e->getFlow() - f);
            v = e->getDest();
        }
    }
}

/**
 * @brief Main function implementing the Edmonds-Karp algorithm for maximum flow.
 * @param g Pointer to the graph.
 * @param source The ID of the source node.
 * @param target The ID of the target (sink) node.
 * @complexity O(V * E^2), where V is the total number of vertices and E is the total number of edges. This is the theoretical upper bound.
 */
template <class T>
void edmondsKarp(Graph<T> *g, int source, int target) {
    Vertex<T>* s = g->findVertex(source);
    Vertex<T>* t = g->findVertex(target);

    for (auto v : g->getVertexSet()) {
        for (auto e : v->getAdj())
            e->setFlow(0);
    }

    while (findAugmentingPath(g, s, t)) {
        double f = findMinResidualAlongPath(s, t);
        augmentFlowAlongPath(s, t, f);
    }
}


#endif //DA2026_PRJ1_T07_G01_EDMONDSKARP_H