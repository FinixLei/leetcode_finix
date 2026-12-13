type Record struct {
    Val int
    Id int
}

func twoSum(nums []int, target int) []int {
    numsSize := len(nums)
    var records []Record
    for i:=0; i<numsSize; i++ {
        records = append(records, Record{Val: nums[i], Id: i,})
    }

    slices.SortFunc(records, func(a, b Record) int {
        return a.Val - b.Val
    })

    left := 0
    right := len(records) - 1

    for left < right {
        tmp := records[left].Val + records[right].Val
        if tmp == target {
            return []int{records[left].Id, records[right].Id}
        } else if tmp < target {
            left ++
        } else {
            right --
        }
    }
    return []int{}
}

