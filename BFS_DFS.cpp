/*BFS pseudo code
BFS(Graph, start):
    Create an empty queue Q
    Create a visited array
    Mark start as visited
    Insert start into Q

    WHILE Q is not empty:
        vertex = Remove front of Q
        PRINT vertex

        FOR each neighbour of vertex:
            IF neighbour is not visited:
                Mark neighbour as visited
                Insert neighbour into Q
    END WHILE
*/

/*DFS pseudo code
DFS(Graph, start):
    Create a visited array
    Mark start as visited
    PRINT start

    FOR each neighbour of start:
        IF neighbour is not visited:
            DFS(Graph, neighbour)
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;


void BFS(int start, vector<int> adj[], int vertices) {

    bool visited[100] = {false};

    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS Traversal: ";

    while (!q.empty()) {

        int current = q.front();
        q.pop();

        cout << current << " ";

        for (int neighbour : adj[current]) {

            if (!visited[neighbour]) {

                visited[neighbour] = true;
                q.push(neighbour);
            }
        }
    }

    cout << endl;
}


void DFS(vector<int> adj[], int vertex,
         vector<bool>& visited) {

    visited[vertex] = true;

    cout << vertex << " ";

    for (int neighbour : adj[vertex]) {

        if (!visited[neighbour]) {

            DFS(adj, neighbour, visited);
        }
    }
}

int main() {

    int vertices, edges;

    cout << "Enter number of vertices: ";
    cin >> vertices;

    vector<int> adj[100];

    cout << "Enter number of edges: ";
    cin >> edges;

    cout << "Enter edges (u v):\n";

    for (int i = 0; i < edges; i++) {

        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int start;

    cout << "Enter starting vertex: ";
    cin >> start;


    BFS(start, adj, vertices);

    cout << "Enter starting vertex: ";
    if (!(cin >> start) || start < 0 || start >= vertices) {
        cout << "Invalid starting vertex.\n";
        return 1;
    }

    cout << "BFS: ";
    BFS(start, adj, vertices);

    vector<bool> visited(vertices, false);
    cout << "\nDFS: ";
    DFS(adj, start, visited);
    cout << endl;

    return 0;
}
