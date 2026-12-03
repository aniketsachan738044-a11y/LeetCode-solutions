/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
 class Solution {
public:
    // Inorder predecessor: rightmost node in the left subtree
    TreeNode* iop(TreeNode* root) {
        TreeNode* pred = root->left;
        while (pred->right != nullptr) {
            pred = pred->right;
        }
        return pred;
    }

    TreeNode* deleteNode(TreeNode* root, int key) {
        if (root == nullptr) return nullptr;

        if (root->val == key) {
            // Case 1: no child
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                return nullptr;
            }

            // Case 2: one child
            if (root->left == nullptr || root->right == nullptr) {
                TreeNode* child = (root->left != nullptr) ? root->left : root->right;
                delete root;
                return child;
            }

            // Case 3: two children
            // Copy the predecessor's value into root, then delete the predecessor
            TreeNode* pred = iop(root);
            root->val = pred->val;
            root->left = deleteNode(root->left, pred->val);
        }
        else if (root->val > key) {   // go left
            root->left = deleteNode(root->left, key);
        }
        else {                        // go right
            root->right = deleteNode(root->right, key);
        }
        return root;
    }
};