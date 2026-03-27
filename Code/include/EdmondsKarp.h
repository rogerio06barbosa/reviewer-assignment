//
// Created by roger on 27/03/2026.
//

#ifndef DA2026_PRJ1_T07_G01_EDMONDSKARP_H
#define DA2026_PRJ1_T07_G01_EDMONDSKARP_H

#include "../data_structures/Graph.h"

// Function to test the given vertex 'w' and visit it if conditions are met
template <class T>
void testAndVisit(std::queue< Vertex<T>*> &q, Edge<T> *e, Vertex<T> *w, double residual);

// Function to find an augmenting path using Breadth-First Search
template <class T>
bool findAugmentingPath(Graph<T> *g, Vertex<T> *s, Vertex<T> *t);

// Function to find the minimum residual capacity along the augmenting path
template <class T>
double findMinResidualAlongPath(Vertex<T> *s, Vertex<T> *t);

// Main function implementing the Edmonds-Karp algorithm
// Function to augment flow along the abetweenugmenting path with the given flow value
template <class T>
void augmentFlowAlongPath(Vertex<T> *s, Vertex<T> *t, double f);

template <class T>
void edmondsKarp(Graph<T> *g, int source, int target);

#endif //DA2026_PRJ1_T07_G01_EDMONDSKARP_H