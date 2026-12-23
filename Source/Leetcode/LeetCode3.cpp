
class Solution {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        // Neu cay rong
        if (root == nullptr) {
            return new TreeNode(val);
        }

        // Neu gia tri nho hon node hien tai
        if (val < root->val) {
            root->left = insertIntoBST(root->left, val);
        }
        // Neu gia tri lon hon node hien tai
        else if (val > root->val) {
            root->right = insertIntoBST(root->right, val);
        }

        return root;
    }
};
