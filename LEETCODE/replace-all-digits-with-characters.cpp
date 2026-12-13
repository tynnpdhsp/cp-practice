// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

class Solution {
public:
    string replaceDigits(string s) {
        for (int i = 1; i < s.size(); i += 2)
            s[i] = s[i - 1] + s[i] - '0';

        return s;
    }
};

/*
- Với mỗi i lẻ thì s[i] = s[i - 1] + (s[i] - '0'), sửa trực tiếp trên s; độ phức tạp O(n).
*/
