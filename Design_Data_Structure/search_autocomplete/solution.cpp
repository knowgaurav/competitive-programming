#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;

// Trie node with cached top-3 sentences for instantaneous O(1) prefix lookup.
struct TrieNode {
    unordered_map<char, TrieNode*> children;
    vector<string> top_3; // Pre-ranked top 3 historical sentences with this prefix
};

class Trie {
    TrieNode* root;
    unordered_map<string, int> freq; // Global frequency tracker for all completed sentences

    TrieNode* curr_node; // Current trie node corresponding to current input session prefix
    string curr_s;       // Accumulated prefix string in the active typing session

public:
    Trie(){
        root = new TrieNode();
        curr_node = root;
        curr_s = "";
    }

    // Insert sentence into Trie and update top_3 cache along the ancestor path
    void insert(string &s, int count){
        TrieNode* curr = root;
        freq[s] += count;
        
        for(char &ch : s){
            if(curr->children.find(ch) == curr->children.end()){
                curr->children[ch] = new TrieNode();
            }

            curr = curr->children[ch];

            // If sentence not yet in top_3 list for this node, add it
            if(find(curr->top_3.begin(), curr->top_3.end(), s) == curr->top_3.end()){
                curr->top_3.push_back(s);
            }

            // Sort top_3 by frequency descending; tie-break by ASCII alphabetical ascending
            sort(curr->top_3.begin(), curr->top_3.end(), [&]
                (string &s1, string &s2){
                    if(freq[s1] == freq[s2]) return s1 < s2;
                    return freq[s1] > freq[s2];
                }
            );

            // Maintain at most top 3 candidates
            if(curr->top_3.size() > 3){
                curr->top_3.pop_back();
            }
        }
    }

    // Process a single character keystroke during an active search session
    vector<string> traverse(char &ch){
        if(ch == '#'){
            // '#' signals end of current sentence input: commit to history and reset session
            insert(curr_s, 1);
            curr_node = root;
            curr_s = "";
            return {};
        }else{
            // Character typing: advance current node if prefix branch exists
            if(curr_node == nullptr || curr_node->children.find(ch) == curr_node->children.end()){
                curr_node = nullptr; // Prefix path dead-end
                curr_s += ch;
                return {};
            }else{
                curr_node = curr_node->children[ch];
                curr_s += ch;
                return curr_node->top_3; // Return cached top 3 in O(1) time
            }
        }
    }
};

class AutocompleteSystem {
    Trie t;
    int N;

public:
    // Initialize system with historical sentences and their search frequencies
    AutocompleteSystem(vector<string>& sentences, vector<int>& times) {
        t = Trie();
        N = sentences.size();

        for(int i=0; i<N; i++){
            t.insert(sentences[i], times[i]);
        }
    }
    
    // Process input character: return top 3 autocomplete suggestions or end session on '#'
    vector<string> input(char c) {
        return t.traverse(c);
    }
};

/**
 * Your AutocompleteSystem object will be instantiated and called as such:
 * AutocompleteSystem* obj = new AutocompleteSystem(sentences, times);
 * vector<string> param_1 = obj->input(c);
 */

