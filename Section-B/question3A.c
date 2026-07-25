#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define INF 1000000
#define MAX_NODES 100

int main() {
    int total_nodes, total_edges;
    
    if (scanf("%d %d", &total_nodes, &total_edges) != 2) {
        return 0;
    }
    
    int cost_matrix[MAX_NODES][MAX_NODES];
    
    for (int i = 0; i < total_nodes; i++) {
        for (int j = 0; j < total_nodes; j++) {
            cost_matrix[i][j] = INF;
        }
    }
    
    for (int i = 0; i < total_edges; i++) {
        int from_node, to_node, weight;
        scanf("%d %d %d", &from_node, &to_node, &weight);
        cost_matrix[from_node][to_node] = weight;
    }
    
    int start_node, destination_node;
    scanf("%d %d", &start_node, &destination_node);
    
    int shortest_distance[MAX_NODES];
    bool visited_nodes[MAX_NODES];
    int parent_nodes[MAX_NODES];
    
    for (int i = 0; i < total_nodes; i++) {
        shortest_distance[i] = INF;
        visited_nodes[i] = false;
        parent_nodes[i] = -1;
    }
    
    shortest_distance[start_node] = 0;
    
    for (int count = 0; count < total_nodes; count++) {
        int min_distance = INF;
        int current_node = -1;
        
        for (int i = 0; i < total_nodes; i++) {
            if (!visited_nodes[i] && shortest_distance[i] < min_distance) {
                min_distance = shortest_distance[i];
                current_node = i;
            }
        }
        
        if (current_node == -1 || shortest_distance[current_node] == INF) {
            break;
        }
        
        visited_nodes[current_node] = true;
        
        for (int neighbor = 0; neighbor < total_nodes; neighbor++) {
            bool is_not_visited = !visited_nodes[neighbor];
            bool path_exists = (cost_matrix[current_node][neighbor] != INF);
            int new_distance = shortest_distance[current_node] + cost_matrix[current_node][neighbor];
            
            if (is_not_visited && path_exists && new_distance < shortest_distance[neighbor]) {
                shortest_distance[neighbor] = new_distance;
                parent_nodes[neighbor] = current_node;
            }
        }
    }
    
    if (shortest_distance[destination_node] == INF) {
        printf("UNREACHABLE\n");
    } else {
        printf("%d\n", shortest_distance[destination_node]);
        
        int final_path[MAX_NODES];
        int path_length = 0;
        int current_step = destination_node;
        
        while (current_step != -1) {
            final_path[path_length] = current_step;
            path_length++;
            current_step = parent_nodes[current_step];
        }
        
        for (int i = path_length - 1; i >= 0; i--) {
            printf("%d ", final_path[i]);
        }
        printf("\n");
    }
    
    return 0;
}
