#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct Node {
    int left;
    int right;
    int depth;
};

vector<Node> tree;
int n;

// Calculate depth for all nodes using BFS
void calculateDepths() {
    queue<int> q;
    q.push(1);
    tree[1].depth = 1;

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        if (tree[node].left != -1) {
            tree[tree[node].left].depth = tree[node].depth + 1;
            q.push(tree[node].left);
        }
        if (tree[node].right != -1) {
            tree[tree[node].right].depth = tree[node].depth + 1;
            q.push(tree[node].right);
        }
    }
}

// Swap nodes at depths that are multiples of k
void swapNodes(int k) {
    for (int i = 1; i <= n; i++) {
        if (tree[i].depth % k == 0) {
            swap(tree[i].left, tree[i].right);
        }
    }
}

// In-order traversal
void inorderTraversal(int node, vector<int>& result) {
    if (node == -1) return;

    inorderTraversal(tree[node].left, result);
    result.push_back(node);
    inorderTraversal(tree[node].right, result);
}

int main() {
    cin >> n;
    tree.resize(n + 1);

    // Initialize all nodes
    for (int i = 0; i <= n; i++) {
        tree[i].left = -1;
        tree[i].right = -1;
        tree[i].depth = 0;
    }

    // Read tree structure
    for (int i = 1; i <= n; i++) {
        cin >> tree[i].left >> tree[i].right;
    }

    // Calculate depths
    calculateDepths();

    int t;
    cin >> t;

    // Process each k
    for (int i = 0; i < t; i++) {
        int k;
        cin >> k;

        // Swap nodes at depths that are multiples of k
        swapNodes(k);

        // Perform in-order traversal
        vector<int> result;
        inorderTraversal(1, result);

        // Print result
        for (int j = 0; j < result.size(); j++) {
            cout << result[j];
            if (j < result.size() - 1) cout << " ";
        }
        cout << endl;
    }

    return 0;
}
