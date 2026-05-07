#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <algorithm> // Brackets saaf karne ke liye

using namespace std;
map<string, string> diary;

// Faltu characters saaf karne ka function
string clean(string s) {
    string r = "";
    for(char c : s) if(c != '(' && c != ')' && c != ' ') r += c;
    return r;
}

void executeDeepLine(string line) {
    // 1. MATH LOGIC (+)
    if (line.find("+") != string::npos) {
        size_t eqPos = line.find("=");
        size_t plusPos = line.find("+");

        string resVar = clean(line.substr(5, eqPos - 5)); 
        string v1 = clean(line.substr(eqPos + 1, plusPos - eqPos - 1));
        string v2 = clean(line.substr(plusPos + 1));

        if (diary.count(v1) && diary.count(v2)) {
            int total = stoi(diary[v1]) + stoi(diary[v2]);
            diary[resVar] = to_string(total);
        }
    }
    // 1. MATH LOGIC (-)
    if (line.find("-") != string::npos) {
        size_t eqPos = line.find("=");
        size_t plusPos = line.find("-");

        string resVar = clean(line.substr(5, eqPos - 5)); 
        string v1 = clean(line.substr(eqPos + 1, plusPos - eqPos - 1));
        string v2 = clean(line.substr(plusPos + 1));

        if (diary.count(v1) && diary.count(v2)) {
            int total = stoi(diary[v1]) - stoi(diary[v2]);
            diary[resVar] = to_string(total);
        }
    }
    // 2. NORMAL SAVE
    else if (line.find("save") != string::npos) {
        size_t eqPos = line.find("=");
        string varName = clean(line.substr(5, eqPos - 5));
        string varVal = clean(line.substr(eqPos + 1));
        diary[varName] = varVal;
    }
    // 3. START WRITING
    else if (line.find("start_writing") != string::npos) {
        size_t start = line.find("(") + 1;
        size_t end = line.find_last_of(")");
        string content = clean(line.substr(start, end - start));

        if (diary.count(content)) cout << diary[content] << endl;
        else cout << " Variable '" << content << "' not found" << endl;
    }
}

int main() {
    ifstream deepFile("script.deep");
    string line;
    if (deepFile.is_open()) {
        while (getline(deepFile, line)) if (!line.empty()) executeDeepLine(line);
        deepFile.close();
    }
    return 0;
}
