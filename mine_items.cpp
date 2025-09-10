#include<iostream>
#include<bits/stdc++.h>

using namespace std;

int min_sup = 2;

struct FPNode{
    char val;
    int count;
    vector<FPNode*> links;
    FPNode* parent;
};

void printTree(FPNode* node, int depth = 0) {
    if (node == nullptr) return;

    // Print current node with indentation
    if (node->val != 0) { // skip printing root
        for (int i = 0; i < depth; i++) cout << "   ";
        cout << node->val << ":" << node->count << endl;
    }

    // Print children
    for (auto child : node->links) {
        printTree(child, depth + 1);
    }
}

// Function to build FP-Tree from conditional pattern base
FPNode* buildConditionalFPTree(const vector<pair<vector<char>, int>>& patterns) {
    if (patterns.empty()) return nullptr;
    
    // Count frequency of each item in conditional patterns
    map<char, int> itemCount;
    for (const auto& pattern : patterns) {
        for (char item : pattern.first) {
            itemCount[item] += pattern.second;
        }
    }
    
    // Filter items with minimum support
    map<char, int> frequentItems;
    for (const auto& item : itemCount) {
        if (item.second >= min_sup) {
            frequentItems[item.first] = item.second;
        }
    }
    
    if (frequentItems.empty()) return nullptr;
    
    // Sort by frequency (descending)
    vector<pair<char, int>> sortedItems(frequentItems.begin(), frequentItems.end());
    sort(sortedItems.begin(), sortedItems.end(), 
         [](const auto& a, const auto& b) {
             return a.second > b.second;
         });
    
    // Create root
    FPNode* root = new FPNode();
    root->val = 0;
    root->count = 0;
    root->parent = nullptr;
    
    // Insert each pattern into the tree
    for (const auto& pattern : patterns) {
        // Filter and sort items in this pattern according to frequency order
        vector<char> filteredPattern;
        for (const auto& sortedItem : sortedItems) {
            if (find(pattern.first.begin(), pattern.first.end(), sortedItem.first) != pattern.first.end()) {
                filteredPattern.push_back(sortedItem.first);
            }
        }
        
        // Insert pattern into tree
        FPNode* current = root;
        for (char item : filteredPattern) {
            bool found = false;
            for (FPNode* child : current->links) {
                if (child->val == item) {
                    child->count += pattern.second;
                    current = child;
                    found = true;
                    break;
                }
            }
            if (!found) {
                FPNode* newNode = new FPNode();
                newNode->val = item;
                newNode->count = pattern.second;
                newNode->parent = current;
                current->links.push_back(newNode);
                current = newNode;
            }
        }
    }
    
    return root;
}

// Function to mine frequent patterns recursively
void minePatterns(const vector<pair<vector<char>, int>>& conditionalPatterns, 
                  vector<char> currentPattern, 
                  vector<vector<char>>& frequentPatterns) {
    
    // Build conditional FP-tree
    FPNode* conditionalTree = buildConditionalFPTree(conditionalPatterns);
    
    if (conditionalTree == nullptr) return;
    
    // Count frequency of each item in conditional tree
    map<char, int> itemFreq;
    function<void(FPNode*)> countItems = [&](FPNode* node) {
        if (node->val != 0) {
            itemFreq[node->val] += node->count;
        }
        for (FPNode* child : node->links) {
            countItems(child);
        }
    };
    countItems(conditionalTree);
    
    // Process items in ascending frequency order
    vector<pair<char, int>> sortedItems(itemFreq.begin(), itemFreq.end());
    sort(sortedItems.begin(), sortedItems.end(), 
         [](const auto& a, const auto& b) {
             return a.second < b.second;
         });
    
    for (const auto& item : sortedItems) {
        if (item.second >= min_sup) {
            // Create new frequent pattern
            vector<char> newPattern = currentPattern;
            newPattern.push_back(item.first);
            frequentPatterns.push_back(newPattern);
            
            // Generate conditional pattern base for this item
            vector<pair<vector<char>, int>> newConditionalPatterns;
            
            function<void(FPNode*)> collectPatterns = [&](FPNode* node) {
                if (node->val == item.first) {
                    // Traverse back to root to get the pattern
                    vector<char> pattern;
                    FPNode* temp = node->parent;
                    while (temp && temp->val != 0) {
                        pattern.push_back(temp->val);
                        temp = temp->parent;
                    }
                    reverse(pattern.begin(), pattern.end());
                    if (!pattern.empty()) {
                        newConditionalPatterns.push_back({pattern, node->count});
                    }
                }
                for (FPNode* child : node->links) {
                    collectPatterns(child);
                }
            };
            collectPatterns(conditionalTree);
            
            // Recursively mine patterns
            if (!newConditionalPatterns.empty()) {
                minePatterns(newConditionalPatterns, newPattern, frequentPatterns);
            }
        }
    }
    
    // Clean up memory
    function<void(FPNode*)> deleteTree = [&](FPNode* node) {
        for (FPNode* child : node->links) {
            deleteTree(child);
        }
        delete node;
    };
    deleteTree(conditionalTree);
}

int main(){
    vector<pair<string, set<char>>> db = {
        {"T100", {'1','2','5'}},     // I1, I2, I5
        {"T200", {'2','4'}},         // I2, I4
        {"T300", {'2','3'}},         // I2, I3
        {"T400", {'1','2','4'}},     // I1, I2, I4
        {"T500", {'1','3'}},         // I1, I3
        {"T600", {'2','3'}},         // I2, I3
        {"T700", {'1','3'}},         // I1, I3
        {"T800", {'1','2','3','5'}}, // I1, I2, I3, I5
        {"T900", {'1','2','3'}}      // I1, I2, I3
    };

    // Count the frequency of all items from db
    map<char,int> support_one_item_set;
    for(const auto trans:db){
        for(const auto item:trans.second){
            support_one_item_set[item]++;
        }
    }

    map<char, pair<int, vector<FPNode*>>> head;
    for(const auto it:support_one_item_set){
        if(it.second>=min_sup){
            head[it.first] = {it.second,{}};
        }
    }

    vector<pair<char, pair<int, vector<FPNode*>>>> head_vec(head.begin(), head.end());
    // Sort by frequency descending
    sort(head_vec.begin(), head_vec.end(),
         [](auto &a, auto &b) {
             return a.second.first > b.second.first; // compare counts
    });

    cout<<"Head Table (Frequency Descending Order)"<<endl;
    for(const auto it:head_vec){
        cout<<it.first<<" "<<it.second.first<<endl;
    }
    cout<<endl;

    FPNode *root = new FPNode();
    root->val = 0;
    root->count = 0;
    root->links = {};
    root->parent = nullptr;

    // Build FP-Tree
    for(const auto trans:db){
         FPNode *temp = root;
        for(const auto it: head_vec){
            if(find(trans.second.begin(),trans.second.end(),it.first)!=trans.second.end()){
                bool isFound = false;
                for(const auto child: temp->links){
                    if(child->val==it.first) {
                        child->count++; 
                        temp = child;
                        isFound = true;
                        break;
                    }
                }       
                if(!isFound){
                    FPNode *x = new FPNode();
                    x->val = it.first;
                    x->count = 1;
                    x->links = {};
                    temp->links.push_back(x);
                    // also add this new node link to head table
                    head[it.first].second.push_back(x);
                    x->parent = temp;
                    temp = x;
                }
            }
        }
    }

    cout<<"FP-Tree Structure:"<<endl;
    printTree(root);
    cout<<endl;

    vector<pair<char, pair<int, vector<FPNode*>>>> head_vec_2(head.begin(), head.end());
    // Sort by frequency ascending for bottom-up mining
    sort(head_vec_2.begin(), head_vec_2.end(),
         [](auto &a, auto &b) {
             return a.second.first < b.second.first; // compare counts
    });

    cout<<"Head Table (Frequency Ascending Order for Mining)"<<endl;
    for(const auto it:head_vec_2){
        cout<<it.first<<" "<<it.second.first<<endl;
    }
    cout<<endl;

    map<char,pair<vector<pair<vector<char>,int>>,int>> conditional_pattern_base; 

    // Generate conditional pattern bases
    for(const auto &item: head_vec_2){
        vector<pair<vector<char>,int>> conditional_patterns;
        int total_count=0;
        for(const auto &node: item.second.second){  // item.second.second is links
            vector<char> itemset;
            FPNode* temp = node->parent;
            int count = node->count;
            while(temp->val!=0){
                itemset.push_back(temp->val);
                temp = temp->parent;
            }
            reverse(itemset.begin(),itemset.end());
            if(!itemset.empty()) {
                conditional_patterns.push_back({itemset,count});
            }
            total_count+=count;
        }
        conditional_pattern_base[item.first] = {conditional_patterns,total_count};
    }

    // Print conditional pattern bases
    cout<<"Conditional Pattern Bases:"<<endl;
    for(const auto& item : conditional_pattern_base) {
        cout<<"Item "<<item.first<<": ";
        for(const auto& pattern : item.second.first) {
            cout<<"[";
            for(int i = 0; i < pattern.first.size(); i++) {
                cout<<pattern.first[i];
                if(i < pattern.first.size()-1) cout<<",";
            }
            cout<<":"<<pattern.second<<"] ";
        }
        cout<<endl;
    }
    cout<<endl;

    // Mine frequent patterns
    vector<vector<char>> allFrequentPatterns;
    
    // Add single frequent items
    for(const auto& item : head_vec) {
        allFrequentPatterns.push_back({item.first});
    }
    
    // Mine multi-item patterns
    for(const auto& item : head_vec_2) {
        if(!conditional_pattern_base[item.first].first.empty()) {
            vector<char> basePattern = {item.first};
            minePatterns(conditional_pattern_base[item.first].first, basePattern, allFrequentPatterns);
        }
    }

    // Print all frequent patterns
    cout<<"All Frequent Patterns (min_sup = "<<min_sup<<"):"<<endl;
    sort(allFrequentPatterns.begin(), allFrequentPatterns.end(), 
         [](const vector<char>& a, const vector<char>& b) {
             if(a.size() != b.size()) return a.size() < b.size();
             return a < b;
         });
    
    for(const auto& pattern : allFrequentPatterns) {
        cout<<"{";
        for(int i = 0; i < pattern.size(); i++) {
            cout<<pattern[i];
            if(i < pattern.size()-1) cout<<",";
        }
        cout<<"}"<<endl;
    }

    // Clean up memory
    function<void(FPNode*)> cleanup = [&](FPNode* node) {
        for(FPNode* child : node->links) {
            cleanup(child);
        }
        delete node;
    };
    cleanup(root);

    return 0;
}