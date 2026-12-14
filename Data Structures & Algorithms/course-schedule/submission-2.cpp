class Solution {
    // Standard 3-Color cycle detection -> Avoids hash tables overhead
    static constexpr uint8_t UNVISITED = 0;
    static constexpr uint8_t VISITING = 1; // On DFS recursion stack
    static constexpr uint8_t VISITED = 2;  // Cycle-free

public:
    bool canFinish(int num_courses, vector<vector<int>>& prerequisites) {
        // Store adjacency list
        std::vector<std::vector<int>> adj(num_courses);
        for (const auto& prereq : prerequisites)
            adj[prereq[0]].push_back(prereq[1]);

        // Track node states
        std::vector<uint8_t> state(num_courses, UNVISITED);

        auto hasCycle = [&](auto&& self, int course) -> bool {
            if (state[course] == VISITING)
                return true; // Cycle detected
            if (state[course] == VISITED)
                return false; // Already verified

            state[course] = VISITING;

            // Recursively check all the other prerequisites
            for (int next_course : adj[course])
                if (self(self, next_course))
                    return true; // At least one course could not be completed

            // Passed the cycle check
            state[course] = VISITED;

            return false;
        };

        // Check every course one by one
        for (int course = 0; course < num_courses; ++course)
            if (state[course] == UNVISITED && hasCycle(hasCycle, course))
                return false;

        return true; // All is well -> You can graduate :)
    }
};
