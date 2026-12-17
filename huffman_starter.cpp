// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: ______________________  &  ______________________
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- given ----
// Stage key: run this on your answer and show the number to your teacher.
const ll MOD = 1000000007LL;
ll idadd=0;
ll checksum(const string &s)
{
    ll h = 0;
    for (unsigned char b : s)
        h = (h * 131 + b) % MOD;
    return h;
}

// Reads a whole file (text or binary) into a string of bytes.
string readFile(const string &path)
{
    ifstream in(path, ios::binary);
    if (!in)
    {
        cerr << "Cannot open " << path << "\n";
        exit(1);
    }
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
vector<string> partsOf(const string &path)
{
    istringstream in(readFile(path));
    string line;
    vector<string> parts;
    while (getline(in, line))
    {
        if (!line.empty() && line[0] == '#')
        {
            if (line.find("Part") != string::npos)
                parts.push_back("");
            continue;
        }
        if (parts.empty())
            parts.push_back("");
        parts.back() += line + "\n";
    }
    return parts;
}

// Keeps only the '0' and '1' characters (removes line breaks).
string onlyBits(const string &s)
{
    string b;
    for (char c : s)
        if (c == '0' || c == '1')
            b += c;
    return b;
}

vector<pair<int,char>> sort_helper(vector<pair<int,char>> &counts, int type){
    if(type == 1){
        sort(counts.begin(), counts.end(), [](const auto& a, const auto& b) {
            if (a.first != b.first) {
                return a.first > b.first;
            }
            return a.second < b.second;
        });
        return counts;
    }
    if(type == 2){
        sort(counts.begin(), counts.end(), [](const auto& a, const auto& b) {
            if (a.first != b.first) {
                return a.first < b.first;
            }
            return a.second < b.second;
        });
        return counts;
    }
    return counts;
}

#define MAX_SIZE 100

class HuffmanTreeNode {
public:
    // Stores character
    char data;
    // Stores frequency of
    // the character
    int freq;
    
    // Left child of the
    // current node
    HuffmanTreeNode* left;
    // Right child of the
    // current node
    HuffmanTreeNode* right;
    // Initializing the
    // current node
    int id;
    HuffmanTreeNode(char character, int frequency){
        data = character;
        freq = frequency;
        left = right = NULL;
        id=(int)data;
        if(id==36){
            id=256+idadd;
            idadd++;
    }
    }
};

// Custom comparator class
class Compare {
public:
    bool operator()(HuffmanTreeNode* a,HuffmanTreeNode* b){
        // Defining priority on
        // the basis of frequency
        return a->freq > b->freq;
    }
};
class Compare2 {
public:
    bool operator()(HuffmanTreeNode* a,HuffmanTreeNode* b){
        // Defining priority on
        // the basis of frequency
        if(a->freq!=b->freq){
            return a->freq > b->freq;
        }
        else{
            return a->id > b-> id;
        }
        
    }
};

// Function to generate Huffman
// Encoding Tree
template <typename Compare>
HuffmanTreeNode* generateTree(priority_queue<HuffmanTreeNode*,vector<HuffmanTreeNode*>,Compare> pq){
    // We keep on looping till
    // only one node remains in
    // the Priority Queue
    while (pq.size() != 1) {
        // Node which has least
        // frequency
        HuffmanTreeNode* left = pq.top();
        // Remove node from
        // Priority Queue
        pq.pop();
        // Node which has least
        // frequency
        HuffmanTreeNode* right = pq.top();
        // Remove node from
        // Priority Queue
        pq.pop();
        // A new node is formed
        // with frequency left->freq
        // + right->freq
        // We take data as '$'
        // because we are only
        // concerned with the
        // frequencyndungukibe02@gmail.com
        HuffmanTreeNode* node = new HuffmanTreeNode('$',
                                  left->freq + right->freq);
        node->left = left;
        node->right = right;
        // Push back node
        // created to the
        // Priority Queue
        pq.push(node);
    }

    return pq.top();
}

// Function to print the
// huffman code for each
// character.


// It uses  map codes to store the codes
void printCodes(HuffmanTreeNode* root,
                unordered_map<char, string>& codes,
                string current_code) {

    if (!root) return;

    if (!root->left && !root->right) {
        codes[root->data] = current_code;
        return;
    }

    printCodes(root->left, codes, current_code + "0");
    printCodes(root->right, codes, current_code + "1");
}
//function that makes a character to become a 8bit binary ASCiii code
string toBinary8(char c) {
    string result = "";
    int x = (unsigned char)c;

    for (int i = 7; i >= 0; i--) {
        result += ((x >> i) & 1) + '0';
    }

    return result;
}

HuffmanTreeNode* HuffmanCodes(char data[], int freq[], int size,
                  unordered_map<char, string>& codes) {

    priority_queue<HuffmanTreeNode*,
                   vector<HuffmanTreeNode*>,
                   Compare> pq;

    for (int i = 0; i < size; i++) {
        HuffmanTreeNode* newNode =
            new HuffmanTreeNode(data[i], freq[i]);

        pq.push(newNode);
    }

    HuffmanTreeNode* root = generateTree(pq);

    printCodes(root, codes, "");
    return root;
}
void serial(HuffmanTreeNode* root,string &ans){
    if(root->left==nullptr&&root->right==nullptr){
        ans+='1';
        ans+=toBinary8(root->data) ;
    }
    else{
        ans+='0';
        if(root->left!=nullptr){
            serial(root->left,ans);
        }
        if(root->right!=nullptr){
            serial(root->right,ans);
        }
    }

}
char b8tochar(string b){
    char cha = static_cast<char>(std::bitset<8>(b).to_ulong());
    return cha;
}



// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.
string solveStep1(){ 
    string s = readFile("s1_text.txt");
    string output = "";
    unordered_map<char,int> frequency;
    vector<pair<int,char>> counts;
    for(int i = 0; i < s.size();i++){
        frequency[s[i]] += 1;
    }
    pair<int,char> others;
    if(frequency[' '] > 0){
        others.first = frequency[' '];
        others.second = ' ';
        counts.push_back(others);
    }
    for(char c = 'a'; c <= 'z';c++){
        if(frequency[c] > 0){
            others.first = frequency[c];
            others.second = c;
            counts.push_back(others);
        }
    }
    for(char c = 'A'; c <= 'Z';c++){
        if(frequency[c] > 0){
            others.first = frequency[c];
            others.second = c;
            counts.push_back(others);
        }
    }
    string chars = ".,!?;:'\"-()";
    for (char c : chars) {
        if(frequency[c] > 0){
            others.first = frequency[c];
            others.second = c;
            counts.push_back(others);
        }
    }
    
    sort_helper(counts,1);
    for(pair<int,char> p : counts){
        char t = p.second;
        output += t;
    }
    return output;
}
string solveStep2(const char * fi,int rn){ 
    freopen(fi, "r", stdin);
    unordered_map<string, int> se;
    for (int k = 0; k < rn; k++)
    {
        int m;
        string e;
        cin >> m >> e;
        se[e] = m;
    }
    string c;
    cin >> c;
    ll sz = c.size();
    string cur;
    string ans;
    for (int y = 0; y < sz; y++)
    {
        cur.push_back(c[y]);
        auto it = se.find(cur);
        if (it != se.end())
        {
            char ok = (char)it->second;
            cur.clear();

            ans += ok;
        }
    }
    return ans;
}
string solveStep3(){ 
    return solveStep2("clue1_codebook.txt",37);
}
string solveStep4(){  
    vector<pair<int,char>> counts;
    freopen("s4_queue.txt", "r", stdin);
    pair<int,char> item;
    
    for(int i = 0; i < 20; i++){
        cin >> item.first >> item.second;
        counts.push_back(item);
    }
    sort_helper(counts,2);
    string output = "";
    for(pair<int,char> items : counts){
        output += items.second;
    }
    return output;
}
string solveStep5() {
    unordered_map<char,string> global_map;
    vector<char> data1;
    vector<int> freq1;
    vector<char> present;
    int in1;
    int in2;
    freopen("s5_freq.txt", "r", stdin);
    for(int i = 0; i < 9;i++){
       cin >> in1 >> in2;
       data1.push_back((char)(in1));
       present.push_back((char)(in1));
       freq1.push_back(in2); 
    }
    char data[data1.size()];
    for(int i = 0; i < data1.size();i++){
        data[i] = data1[i];
    }
    int freq[freq1.size()];
    for(int i = 0; i < freq1.size();i++){
        freq[i] = freq1[i];
    }
    int size = sizeof(data) / sizeof(data[0]);
    HuffmanCodes(data, freq, size,global_map);
    sort(present.begin(),present.end());
    string ans = "";
    for(char element : present){
        ans += global_map[element];
    }
    return ans;
}
string solveStep6() { /* clue2_frequency_scroll.txt (in clue2.zip) */ return ""; }
string solveStep7() { 
     vector<char> data1;
     vector<int> freq1;
    int in1;
    int in2;
    freopen("s7_freq.txt", "r", stdin);
    for(int i = 0; i < 8;i++){
       cin >> in1 >> in2;
       data1.push_back((char)(in1));
    freq1.push_back(in2); 
     }
    char data[data1.size()];
    for(int i = 0; i < data1.size();i++){
        data[i] = data1[i];
    }
    int freq[freq1.size()];
    for(int i = 0; i < freq1.size();i++){
        freq[i] = freq1[i];}
    
     int size = sizeof(data) / sizeof(data[0]);
    priority_queue<HuffmanTreeNode*,
                   vector<HuffmanTreeNode*>,
                   Compare2> pq;

    for (int i = 0; i < size; i++) {
        HuffmanTreeNode* newNode =
            new HuffmanTreeNode(data[i], freq[i]);

        pq.push(newNode);
    }

    HuffmanTreeNode* nm = generateTree(pq);
    
    string ans = "";
    serial(nm,ans);
    
     return ans;
    }
string solveStep8() { 
    freopen("clue3_tree_map.txt","r",stdin);
    string x;
    int y;
    string z;
    cin>>x>>y>>z;
    ll x1= x.size();
    string c;
    bool st=false;
    
    unordered_map<char,string>bro;
    stack<HuffmanTreeNode*>ok;
    HuffmanTreeNode* root = new HuffmanTreeNode('$', 2);
    ok.push(root);
    for(int i=1;i<x1;i++){

        if(st==false && x[i]=='1'){
                st=true;
        }
        else if(st==true){
            c+=x[i];
            if(c.size()==8){
               
                st=false;
                char k = b8tochar(c);
                HuffmanTreeNode* mm = new HuffmanTreeNode(k, 2);
                if(ok.top()->left==nullptr){
                    ok.top()->left=mm;
                }
                else if(ok.top()->right==nullptr){
                    ok.top()->right=mm;
                    ok.pop();
                }
                c="";
            }
            
        }
        else {
            HuffmanTreeNode* km = new HuffmanTreeNode('$', 2);
            if(ok.top()->left==nullptr){
                    ok.top()->left=km;
                }
            else if(ok.top()->right==nullptr){
                    ok.top()->right=km;
                    ok.pop();
                }
            ok.push(km);
            
        }
          
    }
    printCodes(root, bro, "");
    unordered_map<string,char>yo;
    for (const auto& [key, value] : bro) { 
    yo[value]=key;
}
ll z1 = z.size();
string cur,ans;
for(int q=0;q<z1;q++){
    cur.push_back(z[q]);
        auto it = yo.find(cur);
        if (it != yo.end())
        {
            char ok = (char)it->second;
            cur.clear();

            ans += ok;
        }
}


     return ans; }
string solveStep9() {
    freopen("s9_bits.txt", "r", stdin);
    string s;
    cin >> s;
    
    // Pad the bit string with trailing '0's until its length is a multiple of 8
    while (s.size() % 8 != 0) {
        s += '0';
    }

    string ans = "";
    for (size_t i = 0; i < s.size(); i += 8) {
        string byteStr = s.substr(i, 8);
        unsigned long val = std::stoul(byteStr, nullptr, 2);
        ans += static_cast<char>(val);
    }
    cout << ans.size() << "\n";
    return ans;
}
string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }
string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and its stage key
int main(int argc, char** argv) {
    // if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
    // int step = atoi(argv[1]);
    string answer;
    // switch (step) {
    //     case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
    //     case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
    //     case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
    //     case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
    //     case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
    //     case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
    //     default: cout << "Steps are 1-12\n"; return 0;
    // }
    answer=solveStep8();
    cout << "Step " << 7<< " answer: \n" << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
    
    return 0;
}