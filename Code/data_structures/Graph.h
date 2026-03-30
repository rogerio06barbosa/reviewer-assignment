// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team

#ifndef DA_TP_CLASSES_GRAPH
#define DA_TP_CLASSES_GRAPH

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

template <class T>
class Edge;

/// @brief Represents positive infinity for distance/weight calculations.
#define INF std::numeric_limits<double>::max()

/************************* Vertex  **************************/

/**
 * @brief Represents a node in the graph.
 * @tparam T The type of the information stored in the vertex.
 */
template <class T>
class Vertex {
public:
    /**
     * @brief Constructs a Vertex with the given information.
     * @param in The information to store in this vertex.
     */
    Vertex(T in);

    /**
     * @brief Less-than operator, required by MutablePriorityQueue.
     * @param vertex The vertex to compare against.
     * @return True if this vertex's distance is less than the other's.
     */
    bool operator<(Vertex<T> & vertex) const;

    /** @brief Gets the information stored in the vertex. @return The vertex info. */
    T getInfo() const;

    /** @brief Gets all outgoing edges from this vertex. @return Vector of outgoing edge pointers. */
    std::vector<Edge<T> *> getAdj() const;

    /** @brief Checks if the vertex has been visited. @return True if visited. */
    bool isVisited() const;

    /** @brief Checks if the vertex is currently being processed. @return True if processing. */
    bool isProcessing() const;

    /** @brief Gets the in-degree of the vertex. @return The number of incoming edges. */
    unsigned int getIndegree() const;

    /** @brief Gets the shortest distance to this vertex. @return The distance value. */
    double getDist() const;

    /** @brief Gets the path edge used to reach this vertex (for path reconstruction). @return Pointer to the path edge. */
    Edge<T> *getPath() const;

    /** @brief Gets all incoming edges to this vertex. @return Vector of incoming edge pointers. */
    std::vector<Edge<T> *> getIncoming() const;

    /**
     * @brief Sets the adjacency list directly.
     * @param adj The new vector of outgoing edges.
     */
    void setAdj(std::vector<Edge<T> *> adj);

    /**
     * @brief Sets the information stored in the vertex.
     * @param info The new information value.
     */
    void setInfo(T info);

    /**
     * @brief Sets the visited flag.
     * @param visited The value to set.
     */
    void setVisited(bool visited);

    /**
     * @brief Sets the processing flag.
     * @param processing The value to set.
     */
    void setProcessing(bool processing);

    /** @brief Gets the low value used in Tarjan's SCC algorithm. @return The low value. */
    int getLow() const;

    /**
     * @brief Sets the low value used in Tarjan's SCC algorithm.
     * @param value The low value to set.
     */
    void setLow(int value);

    /** @brief Gets the discovery number used in Tarjan's SCC algorithm. @return The num value. */
    int getNum() const;

    /**
     * @brief Sets the discovery number used in Tarjan's SCC algorithm.
     * @param value The num value to set.
     */
    void setNum(int value);

    /**
     * @brief Sets the in-degree of the vertex.
     * @param indegree The in-degree value to set.
     */
    void setIndegree(unsigned int indegree);

    /**
     * @brief Sets the shortest distance to this vertex.
     * @param dist The distance value to set.
     */
    void setDist(double dist);

    /**
     * @brief Sets the path edge used to reach this vertex.
     * @param path Pointer to the edge to set as path.
     */
    void setPath(Edge<T> *path);

    /**
     * @brief Adds an outgoing edge from this vertex to a destination.
     * @param dest Pointer to the destination vertex.
     * @param w The weight (capacity) of the edge.
     * @return Pointer to the newly created edge.
     */
    Edge<T> * addEdge(Vertex<T> *dest, double w);

    /**
     * @brief Removes an outgoing edge to the vertex with the given info.
     * @param in The info of the destination vertex.
     * @return True if the edge was found and removed.
     */
    bool removeEdge(T in);

    /**
     * @brief Removes all outgoing edges from this vertex.
     */
    void removeOutgoingEdges();

protected:
    T info;                              ///< Information stored in the vertex.
    std::vector<Edge<T> *> adj;          ///< List of outgoing edges.

    bool visited = false;                ///< Visited flag, used by DFS, BFS, Prim, etc.
    bool processing = false;             ///< Processing flag, used by isDAG.
    int low = -1, num = -1;             ///< Used by Tarjan's SCC algorithm.
    unsigned int indegree;               ///< In-degree, used by topological sort.
    double dist = 0;                     ///< Distance, used by shortest path algorithms.
    Edge<T> *path = nullptr;            ///< Path edge used for path reconstruction.

    std::vector<Edge<T> *> incoming;    ///< List of incoming edges.

    int queueIndex = 0;                  ///< Required by MutablePriorityQueue and UFDS.

    /**
     * @brief Deletes an edge and removes it from the destination's incoming list.
     * @param edge Pointer to the edge to delete.
     */
    void deleteEdge(Edge<T> *edge);
};

/********************** Edge  ****************************/

/**
 * @brief Represents a directed edge between two vertices in the graph.
 * @tparam T The type of the information stored in the connected vertices.
 */
template <class T>
class Edge {
public:
    /**
     * @brief Constructs an Edge between two vertices with a given weight.
     * @param orig Pointer to the origin vertex.
     * @param dest Pointer to the destination vertex.
     * @param w The weight (capacity) of the edge.
     */
    Edge(Vertex<T> *orig, Vertex<T> *dest, double w);

    /** @brief Gets the destination vertex. @return Pointer to the destination vertex. */
    Vertex<T> * getDest() const;

    /** @brief Gets the weight (capacity) of the edge. @return The edge weight. */
    double getWeight() const;

    /** @brief Checks if the edge is selected. @return True if selected. */
    bool isSelected() const;

    /** @brief Gets the origin vertex. @return Pointer to the origin vertex. */
    Vertex<T> * getOrig() const;

    /** @brief Gets the reverse edge (for bidirectional edges). @return Pointer to the reverse edge. */
    Edge<T> *getReverse() const;

    /** @brief Gets the current flow through this edge. @return The flow value. */
    double getFlow() const;

    /** @brief Gets the domain of the match represented by this edge. @return The match domain value. */
    int getMatchDomain() const;

    /**
     * @brief Sets whether this edge is selected.
     * @param selected The selection state to set.
     */
    void setSelected(bool selected);

    /**
     * @brief Sets the reverse edge for bidirectional edges.
     * @param reverse Pointer to the reverse edge.
     */
    void setReverse(Edge<T> *reverse);

    /**
     * @brief Sets the flow through this edge.
     * @param flow The flow value to set.
     */
    void setFlow(double flow);

    /**
     * @brief Sets the match domain for this edge.
     * @param matchDomain The domain value representing the quality of the reviewer-submission match.
     */
    void setMatchDomain(int matchDomain);

protected:
    Vertex<T> * dest;          ///< Destination vertex.
    double weight;             ///< Edge weight or capacity.

    bool selected = false;     ///< Whether the edge is selected.

    Vertex<T> *orig;           ///< Origin vertex.
    Edge<T> *reverse = nullptr; ///< Reverse edge, used for bidirectional edges.

    double flow;               ///< Current flow through this edge.

    int matchDomain;           ///< Domain quality of the reviewer-submission match.
};

/********************** Graph  ****************************/

/**
 * @brief Represents a directed weighted graph using an adjacency list.
 * @tparam T The type of the information stored in each vertex.
 */
template <class T>
class Graph {
public:
    /**
     * @brief Destructor. Frees all allocated vertex and edge memory.
     */
    ~Graph();

    /**
     * @brief Finds a vertex with the given content.
     * @param in The content to search for.
     * @return Pointer to the vertex if found, nullptr otherwise.
     */
    Vertex<T> *findVertex(const T &in) const;

    /**
     * @brief Adds a vertex with the given content to the graph.
     * @param in The content for the new vertex.
     * @return True if successful, false if a vertex with that content already exists.
     */
    bool addVertex(const T &in);

    /**
     * @brief Removes the vertex with the given content and all its edges.
     * @param in The content of the vertex to remove.
     * @return True if successful, false if the vertex does not exist.
     */
    bool removeVertex(const T &in);

    /**
     * @brief Adds a directed edge between two vertices.
     * @param sourc The content of the source vertex.
     * @param dest The content of the destination vertex.
     * @param w The weight (capacity) of the edge.
     * @return True if successful, false if either vertex does not exist.
     */
    bool addEdge(const T &sourc, const T &dest, double w);

    /**
     * @brief Adds a directed edge between two vertices with a match domain.
     * @param sourc The content of the source vertex.
     * @param dest The content of the destination vertex.
     * @param w The weight (capacity) of the edge.
     * @param matchDomain The domain quality of the reviewer-submission match.
     * @return True if successful, false if either vertex does not exist.
     */
    bool addEdge(const T &sourc, const T &dest, double w, int matchDomain);

    /**
     * @brief Removes a directed edge between two vertices.
     * @param source The content of the source vertex.
     * @param dest The content of the destination vertex.
     * @return True if successful, false if the edge does not exist.
     */
    bool removeEdge(const T &source, const T &dest);

    /**
     * @brief Adds a bidirectional edge between two vertices.
     * @param sourc The content of the first vertex.
     * @param dest The content of the second vertex.
     * @param w The weight of the edges.
     * @return True if successful, false if either vertex does not exist.
     */
    bool addBidirectionalEdge(const T &sourc, const T &dest, double w);

    /** @brief Gets the number of vertices in the graph. @return The vertex count. */
    int getNumVertex() const;

    /**
     * @brief Removes all vertices and edges from the graph, freeing all memory.
     */
    void clear();

    /** @brief Gets all vertices in the graph. @return Vector of vertex pointers. */
    std::vector<Vertex<T> *> getVertexSet() const;

protected:
    std::vector<Vertex<T> *> vertexSet;   ///< The set of all vertices in the graph.

    double ** distMatrix = nullptr;        ///< Distance matrix for Floyd-Warshall algorithm.
    int **pathMatrix = nullptr;            ///< Path matrix for Floyd-Warshall algorithm.

    /**
     * @brief Finds the index of a vertex with the given content.
     * @param in The content to search for.
     * @return The index of the vertex, or -1 if not found.
     */
    int findVertexIdx(const T &in) const;
};

/**
 * @brief Deletes a 2D integer matrix and frees memory.
 * @param m The matrix to delete.
 * @param n The number of rows.
 */
void deleteMatrix(int **m, int n);

/**
 * @brief Deletes a 2D double matrix and frees memory.
 * @param m The matrix to delete.
 * @param n The number of rows.
 */
void deleteMatrix(double **m, int n);


/************************* Vertex  **************************/

template <class T>
Vertex<T>::Vertex(T in): info(in) {}

template <class T>
Edge<T> * Vertex<T>::addEdge(Vertex<T> *d, double w) {
    auto newEdge = new Edge<T>(this, d, w);
    adj.push_back(newEdge);
    d->incoming.push_back(newEdge);
    return newEdge;
}

template <class T>
bool Vertex<T>::removeEdge(T in) {
    bool removedEdge = false;
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        Vertex<T> *dest = edge->getDest();
        if (dest->getInfo() == in) {
            it = adj.erase(it);
            deleteEdge(edge);
            removedEdge = true;
        }
        else {
            it++;
        }
    }
    return removedEdge;
}

template <class T>
void Vertex<T>::removeOutgoingEdges() {
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        it = adj.erase(it);
        deleteEdge(edge);
    }
}

template <class T>
bool Vertex<T>::operator<(Vertex<T> & vertex) const {
    return this->dist < vertex.dist;
}

template <class T>
T Vertex<T>::getInfo() const {
    return this->info;
}

template <class T>
int Vertex<T>::getLow() const {
    return this->low;
}

template <class T>
void Vertex<T>::setLow(int value) {
    this->low = value;
}

template <class T>
int Vertex<T>::getNum() const {
    return this->num;
}

template <class T>
void Vertex<T>::setNum(int value) {
    this->num = value;
}

template <class T>
std::vector<Edge<T>*> Vertex<T>::getAdj() const {
    return this->adj;
}

template <class T>
bool Vertex<T>::isVisited() const {
    return this->visited;
}

template <class T>
bool Vertex<T>::isProcessing() const {
    return this->processing;
}

template <class T>
unsigned int Vertex<T>::getIndegree() const {
    return this->indegree;
}

template <class T>
double Vertex<T>::getDist() const {
    return this->dist;
}

template <class T>
Edge<T> *Vertex<T>::getPath() const {
    return this->path;
}

template <class T>
std::vector<Edge<T> *> Vertex<T>::getIncoming() const {
    return this->incoming;
}

template <class T>
void Vertex<T>::setInfo(T in) {
    this->info = in;
}

template <class T>
void Vertex<T>::setVisited(bool visited) {
    this->visited = visited;
}

template <class T>
void Vertex<T>::setProcessing(bool processing) {
    this->processing = processing;
}

template <class T>
void Vertex<T>::setIndegree(unsigned int indegree) {
    this->indegree = indegree;
}

template <class T>
void Vertex<T>::setDist(double dist) {
    this->dist = dist;
}

template <class T>
void Vertex<T>::setPath(Edge<T> *path) {
    this->path = path;
}

template <class T>
void Vertex<T>::deleteEdge(Edge<T> *edge) {
    Vertex<T> *dest = edge->getDest();
    auto it = dest->incoming.begin();
    while (it != dest->incoming.end()) {
        if ((*it)->getOrig()->getInfo() == info) {
            it = dest->incoming.erase(it);
        }
        else {
            it++;
        }
    }
    delete edge;
}

/********************** Edge  ****************************/

template <class T>
Edge<T>::Edge(Vertex<T> *orig, Vertex<T> *dest, double w): orig(orig), dest(dest), weight(w) {}

template <class T>
Vertex<T> * Edge<T>::getDest() const {
    return this->dest;
}

template <class T>
double Edge<T>::getWeight() const {
    return this->weight;
}

template <class T>
Vertex<T> * Edge<T>::getOrig() const {
    return this->orig;
}

template <class T>
Edge<T> *Edge<T>::getReverse() const {
    return this->reverse;
}

template <class T>
bool Edge<T>::isSelected() const {
    return this->selected;
}

template <class T>
double Edge<T>::getFlow() const {
    return flow;
}

template <class T>
void Edge<T>::setSelected(bool selected) {
    this->selected = selected;
}

template <class T>
void Edge<T>::setReverse(Edge<T> *reverse) {
    this->reverse = reverse;
}

template <class T>
void Edge<T>::setFlow(double flow) {
    this->flow = flow;
}

template <class T>
void Edge<T>::setMatchDomain(int matchDomain) {
    this->matchDomain = matchDomain;
}

template <class T>
void Vertex<T>::setAdj(std::vector<Edge<T> *> adj) {
    this->adj = adj;
}

/********************** Graph  ****************************/

template <class T>
int Graph<T>::getNumVertex() const {
    return vertexSet.size();
}

template <class T>
std::vector<Vertex<T> *> Graph<T>::getVertexSet() const {
    return vertexSet;
}

template <class T>
Vertex<T> * Graph<T>::findVertex(const T &in) const {
    for (auto v : vertexSet)
        if (v->getInfo() == in)
            return v;
    return nullptr;
}

template <class T>
int Graph<T>::findVertexIdx(const T &in) const {
    for (unsigned i = 0; i < vertexSet.size(); i++)
        if (vertexSet[i]->getInfo() == in)
            return i;
    return -1;
}

template <class T>
bool Graph<T>::addVertex(const T &in) {
    if (findVertex(in) != nullptr)
        return false;
    vertexSet.push_back(new Vertex<T>(in));
    return true;
}

template <class T>
bool Graph<T>::removeVertex(const T &in) {
    for (auto it = vertexSet.begin(); it != vertexSet.end(); it++) {
        if ((*it)->getInfo() == in) {
            auto v = *it;
            v->removeOutgoingEdges();
            for (auto u : vertexSet) {
                u->removeEdge(v->getInfo());
            }
            vertexSet.erase(it);
            delete v;
            return true;
        }
    }
    return false;
}

template <class T>
bool Graph<T>::addEdge(const T &sourc, const T &dest, double w) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    v1->addEdge(v2, w);
    return true;
}

template <class T>
bool Graph<T>::addEdge(const T &sourc, const T &dest, double w, int matchDomain) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    auto e = v1->addEdge(v2, w);
    e->setMatchDomain(matchDomain);
    return true;
}

template <class T>
bool Graph<T>::removeEdge(const T &sourc, const T &dest) {
    Vertex<T> * srcVertex = findVertex(sourc);
    if (srcVertex == nullptr) {
        return false;
    }
    return srcVertex->removeEdge(dest);
}

template <class T>
bool Graph<T>::addBidirectionalEdge(const T &sourc, const T &dest, double w) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    auto e1 = v1->addEdge(v2, w);
    auto e2 = v2->addEdge(v1, w);
    e1->setReverse(e2);
    e2->setReverse(e1);
    return true;
}

inline void deleteMatrix(int **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

inline void deleteMatrix(double **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

template <class T>
int Edge<T>::getMatchDomain() const {
    return this->matchDomain;
}

template <class T>
void Graph<T>::clear() {
    for (auto v : vertexSet) {
        v->removeOutgoingEdges();
    }
    for (auto v : vertexSet) {
        delete v;
    }
    vertexSet.clear();
}

template <class T>
Graph<T>::~Graph() {
    clear();
    deleteMatrix(distMatrix, vertexSet.size());
    deleteMatrix(pathMatrix, vertexSet.size());
}

#endif /* DA_TP_CLASSES_GRAPH */