#include "connectivity.hpp"
#include <queue>

bool is_connected(const MechanicalModel& model) {
    int n = model.points.size();
    int active_count = 0;
    int start_index = -1;
    for (int i = 0; i < n; i++) {
        if (model.points[i].active) {
            active_count += 1;
            if (active_count == 1) {
                start_index = i;
            }
        }
    }

    if (active_count <= 0) {
        return false;
    }
    std::vector<bool> visited(n, false);
    std::queue<int> queue;
    queue.push(start_index);
    visited[start_index] = true;
    int visited_count = 1;

    while (!queue.empty()) {
        int current = queue.front();
        queue.pop();

        for (int i = 0; i < model.springs.size(); i++) {
            const Spring& spring = model.springs[i];

            int neighbour = -1;

            if (spring.i == current) {
                neighbour = spring.j;
            } else if (spring.j == current) {
                neighbour = spring.i;
            } else {
                continue;
            }

            if (!model.points[neighbour].active || visited[neighbour]) {
                continue;
            }
            queue.push(neighbour);
            visited[neighbour] = true;
            visited_count += 1;
        }
    }
    return active_count == visited_count;
}