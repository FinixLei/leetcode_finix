/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */

// Way-1

class Solution {
private:
    void getChain(TreeNode* root, TreeNode* t, vector<TreeNode *>& vec) {
        vec.push_back(root);
        if (root == t || root->val == t->val) {
            return;
        }
        if (root->val < t->val) {
            getChain(root->right, t, vec);
            return;
        }
        // root->val > t->val
        getChain(root->left, t, vec);
    }
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        vector<TreeNode *> v1, v2;
        getChain(root, p, v1);
        getChain(root, q, v2);

        const int minSize = min(v1.size(), v2.size());
        TreeNode * ans = nullptr;
        for (int i=0; i<minSize; i++) {
            if (v1[i] == v2[i]) ans = v1[i];
            else break;
        }
        return ans;
    }
};

// Way-2

class Solution {
private:
    TreeNode * search(TreeNode* root, TreeNode* left, TreeNode* right) {
        if (left->val <= root->val && root->val <= right->val) return root;
        if (left->val <= root->val && right->val <= root->val) {
            return search(root->left, left, right);
        }
        return search(root->right, left, right);
    }
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        TreeNode * left = p->val < q->val ? p : q;
        TreeNode * right = (left == p) ? q : p;
        return search(root, left, right);
    }
};

