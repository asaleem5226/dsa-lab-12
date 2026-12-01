#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>
#include <queue>

using namespace std;

bool readInteger(const string& prompt, int& value) {
    while (true) {
        cout << prompt << flush;

        if (cin >> value) {
            return true;
        }

        if (cin.eof()) {
            return false;
        }

        cout << "Please enter a valid integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

class Graph {
private:
    struct Edge {
        int neighbor;
        int id;
    };

    int vertexCount = 0;
    int nextEdgeId = 0;
    vector<vector<Edge>> adjacencyList;

    void dfsTraversalHelper(int current, vector<bool>& visited,
                            vector<int>& order) const {
        visited[current] = true;
        order.push_back(current);

        for (const Edge& edge : adjacencyList[current]) {
            if (!visited[edge.neighbor]) {
                dfsTraversalHelper(edge.neighbor, visited, order);
            }
        }
    }

    // parentEdgeId lets DFS tell the edge back to the parent apart
    // from a different edge connecting to that same parent.
    bool cycleDfsHelper(int current, int parentEdgeId,
                        vector<bool>& visited) const {
        visited[current] = true;

        for (const Edge& edge : adjacencyList[current]) {
            if (edge.id == parentEdgeId) {
                continue;
            }

            if (visited[edge.neighbor]) {
                return true;
            }

            if (cycleDfsHelper(edge.neighbor, edge.id, visited)) {
                return true;
            }
        }

        return false;
    }

public:
    void initialize(int numberOfVertices) {
        vertexCount = numberOfVertices;
        nextEdgeId = 0;
        adjacencyList.clear();
        adjacencyList.resize(static_cast<size_t>(numberOfVertices));
    }

    int getVertexCount() const {
        return vertexCount;
    }

    void addEdge(int first, int second) {
        int edgeId = nextEdgeId++;

        adjacencyList[first].push_back({second, edgeId});

        // For an undirected graph, add the reverse connection too.
        // A self-loop needs only one entry.
        if (first != second) {
            adjacencyList[second].push_back({first, edgeId});
        }
    }

    void sortNeighbors() {
        for (vector<Edge>& neighbors : adjacencyList) {
            sort(neighbors.begin(), neighbors.end(),
                 [](const Edge& first, const Edge& second) {
                     if (first.neighbor != second.neighbor) {
                         return first.neighbor < second.neighbor;
                     }
                     return first.id < second.id;
                 });
        }
    }

    void printAdjacencyList() const {
        cout << "\nAdjacency List:\n";

        for (int vertex = 0; vertex < vertexCount; vertex++) {
            cout << vertex << " -> ";

            if (adjacencyList[vertex].empty()) {
                cout << "(none)";
            } else {
                for (size_t i = 0; i < adjacencyList[vertex].size(); i++) {
                    cout << adjacencyList[vertex][i].neighbor;

                    if (i + 1 < adjacencyList[vertex].size()) {
                        cout << " ";
                    }
                }
            }

            cout << "\n";
        }
    }

    vector<int> breadthFirstSearch(int start) const {
        vector<bool> visited(vertexCount, false);
        vector<int> order;
        queue<int> pending;

        visited[start] = true;
        pending.push(start);

        while (!pending.empty()) {
            int current = pending.front();
            pending.pop();
            order.push_back(current);

            for (const Edge& edge : adjacencyList[current]) {
                if (!visited[edge.neighbor]) {
                    visited[edge.neighbor] = true;
                    pending.push(edge.neighbor);
                }
            }
        }

        return order;
    }

    vector<int> depthFirstSearch(int start) const {
        vector<bool> visited(vertexCount, false);
        vector<int> order;

        dfsTraversalHelper(start, visited, order);
        return order;
    }

    bool containsCycle() const {
        vector<bool> visited(vertexCount, false);

        // Check every component, including components not connected
        // to the vertex used to start BFS or DFS.
        for (int vertex = 0; vertex < vertexCount; vertex++) {
            if (!visited[vertex] &&
                cycleDfsHelper(vertex, -1, visited)) {
                return true;
            }
        }

        return false;
    }
};

bool requireGraph(const Graph& graph) {
    if (graph.getVertexCount() == 0) {
        cout << "Build a graph first using menu option 1.\n";
        return false;
    }

    return true;
}

bool readStartingVertex(const Graph& graph, int& start) {
    while (true) {
        if (!readInteger(
                "Enter starting vertex (0 to " +
                    to_string(graph.getVertexCount() - 1) + "): ",
                start)) {
            return false;
        }

        if (start >= 0 && start < graph.getVertexCount()) {
            return true;
        }

        cout << "Invalid vertex. Choose a number from 0 to "
             << graph.getVertexCount() - 1 << ".\n";
    }
}

void printTraversal(const string& name, const vector<int>& order) {
    cout << name << " order: ";

    for (size_t i = 0; i < order.size(); i++) {
        if (i > 0) {
            cout << " -> ";
        }
        cout << order[i];
    }

    cout << "\n";
}

void printCycleResult(const Graph& graph) {
    if (graph.containsCycle()) {
        cout << "Cycle Detected in Graph\n";
    } else {
        cout << "No Cycle Found in Graph\n";
    }
}

void buildGraph(Graph& graph) {
    int numberOfVertices;
    int numberOfEdges;

    if (!readInteger("Enter number of vertices N: ", numberOfVertices) ||
        !readInteger("Enter number of edges E: ", numberOfEdges)) {
        return;
    }

    if (numberOfVertices <= 0 || numberOfEdges < 0) {
        cout << "N must be positive and E cannot be negative.\n";
        return;
    }

    Graph newGraph;
    newGraph.initialize(numberOfVertices);

    for (int i = 0; i < numberOfEdges; i++) {
        int first;
        int second;

        while (true) {
            cout << "Edge " << i + 1 << ":\n";

            if (!readInteger("  Enter first vertex: ", first) ||
                !readInteger("  Enter second vertex: ", second)) {
                return;
            }

            if (first < 0 || first >= numberOfVertices ||
                second < 0 || second >= numberOfVertices) {
                cout << "Vertices must be between 0 and "
                     << numberOfVertices - 1 << ". Try this edge again.\n";
                continue;
            }

            newGraph.addEdge(first, second);
            break;
        }
    }

    newGraph.sortNeighbors();
    graph = std::move(newGraph);

    cout << "\nGraph constructed successfully.\n";
    graph.printAdjacencyList();
}

void runBFS(const Graph& graph) {
    if (!requireGraph(graph)) {
        return;
    }

    int start;
    if (!readStartingVertex(graph, start)) {
        return;
    }

    printTraversal("BFS", graph.breadthFirstSearch(start));
}

void runDFS(const Graph& graph) {
    if (!requireGraph(graph)) {
        return;
    }

    int start;
    if (!readStartingVertex(graph, start)) {
        return;
    }

    printTraversal("DFS", graph.depthFirstSearch(start));
}

void runFullLab(const Graph& graph) {
    if (!requireGraph(graph)) {
        return;
    }

    graph.printAdjacencyList();

    int start;
    if (!readStartingVertex(graph, start)) {
        return;
    }

    printTraversal("BFS", graph.breadthFirstSearch(start));
    printTraversal("DFS", graph.depthFirstSearch(start));
    printCycleResult(graph);
}

int main() {
    ios::sync_with_stdio(false);

    // Keep prompts visible before the program waits for input.
    cin.tie(&cout);

    Graph graph;

    while (true) {
        cout << "\n========== GRAPH MENU ==========\n";
        cout << "1. Build or replace the graph\n";
        cout << "2. Display adjacency list\n";
        cout << "3. Run BFS\n";
        cout << "4. Run DFS\n";
        cout << "5. Check for a cycle\n";
        cout << "6. Run the full lab (adjacency list, BFS, DFS, cycle check)\n";
        cout << "0. Exit\n";

        int choice;
        if (!readInteger("Choose an option: ", choice)) {
            cout << "\nInput ended. Exiting.\n";
            break;
        }

        switch (choice) {
            case 1:
                buildGraph(graph);
                break;

            case 2:
                if (requireGraph(graph)) {
                    graph.printAdjacencyList();
                }
                break;

            case 3:
                runBFS(graph);
                break;

            case 4:
                runDFS(graph);
                break;

            case 5:
                if (requireGraph(graph)) {
                    printCycleResult(graph);
                }
                break;

            case 6:
                runFullLab(graph);
                break;

            case 0:
                cout << "Program closed.\n";
                return 0;

            default:
                cout << "Invalid option. Choose 0, 1, 2, 3, 4, 5, or 6.\n";
        }
    }

    return 0;
}