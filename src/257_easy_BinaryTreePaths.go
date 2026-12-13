/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */

func goThrough(paths []*TreeNode, node *TreeNode, res *[]string) {
    if node == nil {
        return
    }
    if node.Left == nil && node.Right == nil {
        pathsSize := len(paths)
        var singleRes string
        for i:=0; i<pathsSize; i++ {
            if i != pathsSize-1 {
                singleRes += fmt.Sprintf("%d->", paths[i].Val)
            } else {
                singleRes += fmt.Sprintf("%d", paths[i].Val)
            }
        }
        *res = append(*res, singleRes)
        return
    }

    if node.Left != nil {
        paths = append(paths, node.Left)
        goThrough(paths, node.Left, res)
        paths = paths[:len(paths)-1]
    }
    if node.Right != nil {
        paths = append(paths, node.Right)
        goThrough(paths, node.Right, res)
        paths = paths[:len(paths)-1]
    }
}
func binaryTreePaths(root *TreeNode) []string {
    var paths []*TreeNode
    var res []string
    if root != nil {
        paths = append(paths, root)
    }
    goThrough(paths, root, &res)
    return res
}

