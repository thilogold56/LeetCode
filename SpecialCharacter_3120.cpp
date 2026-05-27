class Solution {
public:
    int numberOfSpecialChars(string word) {
        
        int count = 0;

        for(char ch = 'A'; ch <= 'Z'; ch++)
        {
            char lower = tolower(ch);

            if(word.find(ch) != -1 &&
               word.find(lower) != -1)
            {
                count++;
            }
        }

        return count;
    }
};
