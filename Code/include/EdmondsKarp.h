//
// Created by roger on 27/03/2026.
//

#ifndef DA2026_PRJ1_T07_G01_EDMONDSKARP_H
#define DA2026_PRJ1_T07_G01_EDMONDSKARP_H

#include "../data_structures/Graph.h"

// Function to test the given vertex 'w' and visit it if conditions are met
template <class T>
void testAndVisit(std::queue< Vertex<T>*> &q, Edge<T> *e, Vertex<T> *w, double residual) {
    // Check if the vertex 'w' is not visited and there is residual capacity
    if (! w->isVisited() && residual > 0) {
        // Mark 'w' as visited, set the path through which it was reached, and enqueue it
        w->setVisited(true);
        w->setPath(e);
        q.push(w);
    }
}

// Function to find an augmenting path using Breadth-First Search
template <class T>
bool findAugmentingPath(Graph<T> *g, Vertex<T> *s, Vertex<T> *t) {
    // Mark all vertices as not visited
    for(auto v : g->getVertexSet()) {
        v->setVisited(false);
    }

   // TO DO
    std::queue<Vertex<T> *> q;
    q.push(s);
    s->setVisited(true);

    while (!q.empty()) {
        Vertex<T> *v = q.front();
        q.pop();

        // Reach Target Node
        if (v == t)
            return true;

        // Verify Forward Edges
        for (auto e : v->getAdj()) {
            Vertex<T> *w = e->getDest();
            double residual = e->getWeight() - e->getFlow();
            testAndVisit(q, e, w, residual);
        }

        // Verify Backward Edges
        for (auto e : v->getIncoming()) {
            Vertex<T> *w = e->getOrig();
            double residual = e->getFlow();
            testAndVisit(q, e, w, residual);
        }
    }

    // Return true if a path to the target is found, false otherwise
    return t->isVisited();
}

// Function to find the minimum residual capacity along the augmenting path
template <class T>
double findMinResidualAlongPath(Vertex<T> *s, Vertex<T> *t) {
    double f = INF;

     // TO DO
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

    // Return the minimum residual capacity
    return f;
}

// Function to augment flow along the abetweenugmenting path with the given flow value
template <class T>
void augmentFlowAlongPath(Vertex<T> *s, Vertex<T> *t, double f) {
    // Traverse the augmenting path and update the flow values accordingly

   // TO DO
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

// Main function implementing the Edmonds-Karp algorithm
template <class T>
void edmondsKarp(Graph<T> *g, int source, int target) {
    // Find source and target vertices in the graph
    Vertex<T>* s = g->findVertex(source);
    Vertex<T>* t = g->findVertex(target);

   // TO DO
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