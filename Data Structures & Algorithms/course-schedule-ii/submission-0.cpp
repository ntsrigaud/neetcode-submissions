class Solution {
    // 3-Color cycle detection
    static constexpr uint8_t UNVISITED = 0;
    static constexpr uint8_t VISITING = 1;
    static constexpr uint8_t VISITED = 2;

public:
    vector<int> findOrder(int num_courses, vector<vector<int>>& prerequisites) {
        // Create adjacency list of prerequisites
        std::vector<std::vector<int>> adj(num_courses);
        for (const auto& prereq : prerequisites)
            adj[prereq[0]].push_back(prereq[1]);

        // Track node states
        std::vector<uint8_t> state(num_courses, UNVISITED);

        // Topologically sorted courses
        std::vector<int> sorted_courses;
        sorted_courses.reserve(num_courses);

        auto hasCycle = [&](auto&& self, int course) -> bool {
            if (state[course] == VISITING)
                return true; // visiting twice -> cycle
            if (state[course] == VISITED)
                return false;

            state[course] = VISITING;

            // Recursively check all the other prerequisites
            for (int nxt_course : adj[course])
                if (self(self, nxt_course))
                    return true; // Could not be completed -> Cycle

            state[course] = VISITED;
            sorted_courses.push_back(course);

            return false;
        };

        // Check the path for every course one by one
        for (int course = 0; course < num_courses; ++course)
            if (state[course] == UNVISITED && hasCycle(hasCycle, course))
                return {};

        return sorted_courses;
    }
};