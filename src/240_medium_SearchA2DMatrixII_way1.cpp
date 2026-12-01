class Solution {
private:
    // last_col: mtx[row_id][last_col] is the last smaller or equal value to target of the row
    // return: ture, target is mtx[row_id][last_col]; false, target does Not exist in this row
    bool binary_search_row(vector<vector<int>>& mtx, int row_id, int target, int& last_col) {
        if (mtx[row_id][0] == target) return true;  // no need to change last_col
        if (mtx[row_id][0] > target) {
            last_col = -1; 
            return false;
        }
        int col_start = 0;
        int col_end = mtx[0].size()-1;
        if (mtx[row_id][col_end] == target) return true;
        if (mtx[row_id][col_end] < target) {
            last_col = col_end;
            return false;
        }

        last_col = 0;
        if (col_start == col_end) return mtx[0][0] == target;

        while (col_start < col_end) {
            int i = col_start + (col_end - col_start) / 2;
            if (mtx[row_id][i] == target) return true;
            else if (mtx[row_id][i] < target) {
                last_col = i;
                col_start = i+1;
            }
            else {  // mtx[row_id][i] > target
                if (mtx[row_id][i-1] < target) {
                    last_col = i-1;
                    return false;
                }
                else if (mtx[row_id][i-1] == target) return true;
                else col_end = i-1;
            }
        }
        return false;
    }

    bool binary_search_col(vector<vector<int>>& mtx, int col_id, int target, int& last_row) {
        if (mtx[0][col_id] == target) return true;
        if (mtx[0][col_id] > target) {
            last_row = -1; 
            return false;
        }
        int row_start = 0;
        int row_end = mtx.size()-1;
        if (mtx[row_end][col_id] == target) return true;
        if (mtx[row_end][col_id] < target) {
            last_row = row_end;
            return false;
        }

        last_row = 0;
        if (row_start == row_end) return mtx[0][0] == target;

        while (row_start < row_end) {
            int i = row_start + (row_end - row_start) / 2;
            if (mtx[i][col_id] == target) return true;
            else if (mtx[i][col_id] < target) {
                last_row = i;
                row_start = i+1;
            }
            else {  // mtx[i][col_id] > target
                if (mtx[i-1][col_id] < target) {
                    last_row = i-1;
                    return false;
                }
                else if (mtx[i-1][col_id] == target) return true;
                else row_end = i-1;
            }
        }
        return false;
    }
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int col_end = matrix[0].size() - 1;
        int last_row = -1;
        
        bool res = binary_search_col(matrix, col_end, target, last_row);
        if (res) return true;
        int first_row = last_row + 1;

        res = binary_search_col(matrix, 0, target, last_row);
        if (res) return true;
        int end_row = last_row;

        int last_col = -1;
        for (int i=first_row; i<=end_row; i++) {
            res = binary_search_row(matrix, i, target, last_col);
            if (res) return true;
        }
        return false;   
    }
};

