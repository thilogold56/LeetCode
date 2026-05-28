class Solution {
public:

    struct TrieNode {
        int child[26];
        int index;

        TrieNode() {
            memset(child, -1, sizeof(child));
            index = -1;
        }
    };

    vector<TrieNode> trie;
    vector<string> container;

    Solution() {
        trie.push_back(TrieNode()); // root
    }

    bool better(int oldIdx, int newIdx) {

        if(oldIdx == -1)
            return true;

        if(container[newIdx].size() < container[oldIdx].size())
            return true;

        if(container[newIdx].size() == container[oldIdx].size()
           && newIdx < oldIdx)
            return true;

        return false;
    }

    void insert(string word, int idx) {

        reverse(word.begin(), word.end());

        int node = 0;

        if(better(trie[node].index, idx))
            trie[node].index = idx;

        for(char ch : word) {

            int c = ch - 'a';

            if(trie[node].child[c] == -1) {
                trie[node].child[c] = trie.size();
                trie.push_back(TrieNode());
            }

            node = trie[node].child[c];

            if(better(trie[node].index, idx))
                trie[node].index = idx;
        }
    }

    int search(string word) {

        reverse(word.begin(), word.end());

        int node = 0;

        for(char ch : word) {

            int c = ch - 'a';

            if(trie[node].child[c] == -1)
                break;

            node = trie[node].child[c];
        }

        return trie[node].index;
    }

    vector<int> stringIndices(vector<string>& wordsContainer,
                              vector<string>& wordsQuery) {

        container = wordsContainer;

        for(int i = 0; i < wordsContainer.size(); i++) {
            insert(wordsContainer[i], i);
        }

        vector<int> ans;

        for(string q : wordsQuery) {
            ans.push_back(search(q));
        }

        return ans;
    }
};
