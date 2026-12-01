class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        if (matrix.empty() || matrix[0].empty()) return false;
        int i = matrix.size() - 1;
        int j = 0; 
        int col_size = matrix[0].size();
        while (j < col_size && i >= 0) {
            if (target == matrix[i][j]) return true;
            if (target > matrix[i][j]) j++;
            else --i;
        }
        return false;
    }
};

