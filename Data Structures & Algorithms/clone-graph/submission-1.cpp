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
public:
    Node* cloneGraph(Node* node) {
        if (!node)
            return nullptr;

        // Map the new copy nodes to the old ones
        std::unordered_map<Node*, Node*> old_new;

        // Recursive dfs to clone node and edges
        auto dfs = [&](auto&& self, Node* cur) -> Node* {
            // Perf: Avoid double hash lookups & unnecessary insert operation
            auto [it, inserted] = old_new.try_emplace(cur, nullptr);
            if (!inserted)
                return it->second;

            // Make a deep-copy of current node
            auto* copy = new Node(cur->val);
            it->second = copy;

            // Perf: Pre-alloc neighbor vectors
            copy->neighbors.reserve(cur->neighbors.size());

            // Make a copy of all neighbors recursively
            for (Node* neighbor : cur->neighbors) {
                copy->neighbors.push_back(self(self, neighbor));
            }

            return copy;
        };

        return dfs(dfs, node);
    }
};
