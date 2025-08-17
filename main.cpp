#include <iostream>
#include <vector>
#include <string>

struct TreeNode {
    int featureIndex;      // Index of feature to split on (-1 if leaf node)
    double threshold;      // Threshold value for the split
    double leafValue;      // Prediction value if leaf node
    TreeNode* left;        // Pointer to left child node
    TreeNode* right;       // Pointer to right child node

    // Constructor for decision node
    TreeNode(int fIndex, double thresh)
        : featureIndex(fIndex), threshold(thresh), leafValue(0), left(nullptr), right(nullptr) {
    }

    // Constructor for leaf node
    TreeNode(double value)
        : featureIndex(-1), threshold(0), leafValue(value), left(nullptr), right(nullptr) {
    }
};

// Recursive function to traverse the tree and print the decision path
void traverseAndExplain(TreeNode* node, const std::vector<double>& features, std::string path = "") {
    if (node == nullptr) return;

    // If this is a leaf node, print the final prediction
    if (node->featureIndex == -1) {
        std::cout << path << " --> Predict: " << node->leafValue << std::endl;
        return;
    }

    int f = node->featureIndex;
    double val = features[f];
    bool goLeft = val <= node->threshold;

    // EXPLAINABILITY: Print the decision at this node, showing feature, value, and threshold
    std::cout << path << "Feature[" << f << "] = " << val << " <= " << node->threshold
        << " ? " << (goLeft ? "Yes" : "No") << std::endl;

    // Traverse left or right child depending on feature test result
    if (goLeft)
        traverseAndExplain(node->left, features, path + "  ");  // Indent path for readability
    else
        traverseAndExplain(node->right, features, path + "  ");
}

int main() {
    // Build a small example decision tree:
    // If feature 0 <= 5.0 -> Predict 10
    // Else if feature 1 <= 3.0 -> Predict 20
    // Else Predict 30
    TreeNode* root = new TreeNode(0, 5.0);
    root->left = new TreeNode(10); // Leaf node with prediction 10
    root->right = new TreeNode(1, 3.0);
    root->right->left = new TreeNode(20);  // Leaf node with prediction 20
    root->right->right = new TreeNode(30); // Leaf node with prediction 30

    // Example input features
    std::vector<double> inputFeatures = { 6.5, 2.0 };

    std::cout << "Decision path for input features: ";
    for (double v : inputFeatures) std::cout << v << " ";
    std::cout << std::endl << std::endl;

    // Start traversal and explanation from the root node
    traverseAndExplain(root, inputFeatures);

    // Clean up dynamically allocated nodes
    delete root->right->right;
    delete root->right->left;
    delete root->right;
    delete root->left;
    delete root;

    return 0;
}
