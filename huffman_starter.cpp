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

// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.
string solveStep1(){ // Jed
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
    
    sort(counts.begin(), counts.end(), [](const auto& a, const auto& b) {
        if (a.first != b.first) {
            return a.first > b.first;
        }
        return a.second < b.second;
    });
    for(pair<int,char> p : counts){
        char t = p.second;
        output += t;
    }
    return output;
}
string solveStep2(const char * fi,int rn){ // Kibe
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
string solveStep3(){ // Kibe
    return solveStep2("clue1_codebook.txt",37);
}
string solveStep4(){  // Jed
    vector<pair<int,char>> counts;
    freopen("s4_queue.txt", "r", stdin);
    pair<int,char> item;
    
    for(int i = 0; i < 20; i++){
        cin >> item.first >> item.second;
        counts.push_back(item);
    }
    sort(counts.begin(), counts.end(), [](const auto& a, const auto& b) {
        if (a.first != b.first) {
            return a.first < b.first;
        }
        return a.second < b.second;
    });
    string output = "";
    for(pair<int,char> items : counts){
        output += items.second;
    }
    return output;
}
string solveStep5() { /* s5_freq.txt            */ return ""; }
string solveStep6() { /* clue2_frequency_scroll.txt (in clue2.zip) */ return ""; }
string solveStep7() { /* s7_freq.txt            */ return ""; }
string solveStep8() { /* clue3_tree_map.txt     (in clue3.zip) */ return ""; }
string solveStep9() { /* s9_bits.txt            */ return ""; }
string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }
string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and its stage key
int main(int argc, char** argv) {
    // if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
    // int step = atoi(argv[1]);
    // string answer;
    // switch (step) {
    //     case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
    //     case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
    //     case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
    //     case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
    //     case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
    //     case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
    //     default: cout << "Steps are 1-12\n"; return 0;
    // }
    int step;
    string answer;
    cout << "Step " << step << " answer: \n" << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
    return 0;
}