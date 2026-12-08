/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
    static constexpr size_t UPPER_BOUND = 101;

public:
    Node* cloneGraph(Node* node) {
        if (!node)
            return nullptr;

        // Max val is 100 and all of them are unique
        std::array<Node*, UPPER_BOUND> clones{}; // Init all to nullptr

        // Recursive dfs to clone node and edges
        auto dfs = [&](auto&& self, const Node* cur) -> Node* {
            const auto idx = static_cast<size_t>(cur->val);
            if (clones[idx])
                return clones[idx];

            // Make a deep-copy of current node
            auto* copy = new Node(cur->val);
            clones[idx] = copy;

            // Perf: Pre-alloc neighbor vectors
            copy->neighbors.reserve(cur->neighbors.size());

            // Make a copy of all neighbors recursively
            for (const Node* neighbor : cur->neighbors) {
                copy->neighbors.push_back(self(self, neighbor));
            }

            return copy;
        };

        return dfs(dfs, node);
    }
};
