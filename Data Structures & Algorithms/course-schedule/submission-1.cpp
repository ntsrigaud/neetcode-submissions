class Solution {
   public:
    bool canFinish(int num_courses, vector<vector<int>>& prerequisites) {
        std::unordered_map<int, std::unordered_set<int>> pre_map;
        pre_map.reserve(num_courses);

        // Seed map for each course & prerequisites
        for (const auto& prereq : prerequisites) pre_map[prereq.front()].insert(prereq.back());

        // Use a set to detect prereq cycle -> IMPOSSIBLE
        std::unordered_set<int> visit;
        visit.reserve(num_courses);

        auto dfs = [&](auto&& self, int course) -> bool {
            if (visit.contains(course)) return false;  // Cycle detected
            if (pre_map[course].empty()) return true;  // No prereq or completed

            visit.insert(course);

            // Recursively check all the other prerequisites
            for (const auto& prereq : pre_map[course])
                if (self(self, prereq) == false)
                    return false;  // At least one course could not be completed

            // Passed the cycle check -> cleanup
            visit.erase(course);
            pre_map[course] = {};  // Avoid revisiting

            return true;  // can be completed
        };

        // Check every course one by one
        for (int course = 0; course < num_courses; ++course)
            if (!dfs(dfs, course)) return false;

        return true;  // All is well -> You can graduate :)
    }
};
