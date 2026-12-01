// Way-1
// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        if (n == 1) return 1;
        if (isBadVersion(1)) return 1;

        int start = 1, end = n;
        while (start < end) {
            int i = start + (end-start)/2;
            if (isBadVersion(i)) {
                end = i;
                if (end-1 == start) return end;
            }
            else {
                start = start == i ? i+1 : i;
            }
        }
        return start;
    }
};

// Way-2
class Solution {
public:
    int firstBadVersion(int n) {
        if (n == 1) return 1;
        if (isBadVersion(1)) return 1;

        int start = 1, end = n;
        while (start < end) {
            int mid = start + (end-start)/2;
            if (isBadVersion(mid)) end = mid;
            else start = mid+1;
        }
        return start;
    }
};

