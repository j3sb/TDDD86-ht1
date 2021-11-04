// alges694 och jonbo278
// Finds the Path between nodes for various search functions
// Implements the search functions for BFS, DFS, A*, Djikstras

#include "costs.h"
#include "trailblazer.h"
#include <pqueue.h>
using namespace std;
vector<Node *> graphSearch(BasicGraph& graph, Vertex* start, Vertex* end, bool inFront);
vector<Node *> getPathFromRoot(Vertex* start, Vertex* end);

// Finds path to start through node.previous
vector<Node *> getPathFromRoot(Vertex* start, Vertex* end){
    vector<Vertex*> path;
    Vertex* currentNode = end;
    while(currentNode != start){
        path.insert(path.begin(), currentNode);
        currentNode = currentNode->previous;
    }
    path.insert(path.begin(), currentNode);
    return path;
}

// Search algorithm for BFS and DFS, only difference is queue (BFS) and stack (DFS) + setColor
vector<Node *> graphSearch(BasicGraph& graph, Vertex* start, Vertex* end, bool inFront){
    vector<Vertex*> Path;
    vector<Vertex*> frontier;
    frontier.push_back(start);
    graph.resetData();

    // searches until there are no more neighboring nodes to visit or goal is found
    while(!frontier.empty()){
        Vertex* currentNode = frontier.front();
        frontier.erase(frontier.begin());
        

        // Used to display in GUI when DFS backtracks 
        if(inFront){
            currentNode->setColor(GRAY);
        }

        // BFS colors like normal
        else{
            currentNode->setColor(GREEN);
        }

        // Checks if current node is goal node
        if(currentNode->m_col == end->m_col && currentNode->m_row == end->m_row){
            Path = getPathFromRoot(start, currentNode);

            // Sets the final path to green while the other visited paths are gray (DFS)
            if(inFront){
                for(Vertex* node: Path){
                node->setColor(GREEN);
                }
            }
            
            return Path;
        }

        // adds all unvisited nodes to the frontier
        for(Vertex* childNode: graph.getNeighbors(currentNode)){

            if(!childNode->visited){
                // no_unvisited = false;
                childNode->visited = true;
                childNode->previous = currentNode;
                childNode->setColor(YELLOW);

                // inFront -> DFS (stack), !inFront -> BFS (queue)
                if(inFront){
                    frontier.insert(frontier.begin(),childNode);
                }
                else{
                    frontier.push_back(childNode);
                }
            }
        }       
    }

    return Path;
}



vector<Node *> depthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {

    //DFS is implemented as BFS but with a stack instead of queue
    return graphSearch(graph, start, end, true);

}

vector<Node *> breadthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {

    //BFS is implemented as DFS but with a queue instead of stack
    return graphSearch(graph, start, end, false);
}

// Searches based on node's cost from start node
vector<Node *> dijkstrasAlgorithm(BasicGraph& graph, Vertex* start, Vertex* end) {
    graph.resetData();

    // Sets all node's cost to infinity
    for(Vertex* node: graph.getNodeSet()){
        node->cost = numeric_limits<double>::infinity();
    }
    vector<Vertex*> shortestPath;
    PriorityQueue<Vertex*> frontier;
    start->cost = 0;
    frontier.enqueue(start, 0);

    // searches until there are no more neighboring nodes to visit or goal is found
    while(!frontier.isEmpty()){
        Vertex* currentNode = frontier.dequeue();
        currentNode->visited = true;
        currentNode->setColor(GREEN);

        // the goal node is found
        if(currentNode->m_col == end->m_col &&  currentNode->m_row == end->m_row){
            shortestPath = getPathFromRoot(start, currentNode);
            return shortestPath;
        }

        // checks the arcs for the cost to travel to neighbor node and adds to priorityQueue
        for(Arc* arc: currentNode->arcs){
            Vertex* childNode = arc->finish;

            if(!childNode->visited){
                double cost = arc->cost + currentNode->cost;

                if(cost < childNode->cost){
                    childNode->cost = cost;
                    childNode->previous = currentNode;
                    frontier.enqueue(childNode,childNode->cost);
                    childNode->setColor(YELLOW);
                }
            }
        }
    }

    return shortestPath;
}

// Searches based on heuristic distance to goal node
vector<Node *> aStar(BasicGraph& graph, Vertex* start, Vertex* end) {
    graph.resetData();

    // set all node's cost to infinity
    for(Vertex* node: graph.getNodeSet()){
        node->cost = numeric_limits<double>::infinity();
    }
    vector<Vertex*> shortestPath;
    PriorityQueue<Vertex*> frontier;
    start->cost = 0;
    frontier.enqueue(start, start->heuristic(end));

    // searches until goal is found or there are no unvisited nodes
    while(!frontier.isEmpty()){
        Vertex* currentNode = frontier.dequeue();
        currentNode->visited = true;
        currentNode->setColor(GREEN);

        // finds path to start when goal node is found
        if(currentNode->m_col == end->m_col &&  currentNode->m_row == end->m_row){
            shortestPath = getPathFromRoot(start, currentNode);
            return shortestPath;
        }

        // adds unvisited neighbors to the priorityQueue
        for(Arc* arc: currentNode->arcs){
            Vertex* childNode = arc->finish;

            if(!childNode->visited){
                double cost = currentNode->cost + arc->cost;

                // sets new cost for neighbor and calculate node's cost to goal
                if(cost < childNode->cost){
                    childNode->cost = cost;
                    childNode->previous = currentNode;
                    frontier.enqueue(childNode,cost + childNode->heuristic(end));
                    childNode->setColor(YELLOW);
                }
            }
         }

    }

    return shortestPath;
}
