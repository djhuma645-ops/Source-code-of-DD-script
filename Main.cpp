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
    for(char c : s) {
        // Sirf alphanumeric aur underscores ko rakho (variables ke liye)
        // Ya phir brackets/spaces ko hatao (math ke liye)
        if(c != '(' && c != ')' && c != ' ' && c != '\r' && c != '\n') r += c;
    }
    return r;
}


void executeDeepLine(string line) {
    // Sabse pehle check karo ki line mein math hai ya nahi
    if (line.find("=") != string::npos && (line.find("+") != string::npos || line.find("-") != string::npos || line.find("*") != string::npos || line.find("/") !=string::npos)) {
        size_t eqPos = line.find("=");
        
        // Variable name nikaalo (chahe 'save' ho ya na ho)
        string resVarPart = line.substr(0, eqPos);
        if(resVarPart.find("save") != string::npos) resVarPart = resVarPart.substr(5);
        string resVar = clean(resVarPart);

                char op;
        if (line.find("+") != string::npos) op = '+';
        else if (line.find("-") != string::npos) op = '-';
        else if (line.find("*") != string::npos) op = '*';
        else if (line.find("/") !=string::npos) op = '/';

        size_t opPos = line.find(op);

        // Variables nikaalo
        string v1 = clean(line.substr(eqPos + 1, opPos - eqPos - 1));
        string v2 = clean(line.substr(opPos + 1));

        if (diary.count(v1) && diary.count(v2)) {
            int val1 = stoi(diary[v1]);
            int val2 = stoi(diary[v2]);
            int total;
            
            if (op == '+') total = val1 + val2;
            else if (op == '-') total = val1 - val2;
            else if (op == '*') total = val1 * val2;
            else if (op == '/') {
    if (val2 != 0) {
        total = val1 / val2;
    } else {
        cout << "Error: Division by zero!" << endl;
        total = 0; // Ya koi default value
    }
}
 // Multiplication logic added!
            
            diary[resVar] = to_string(total);
        }

        return; // Math ho gaya toh aage mat jao
    }
    
    // ... baaki normal save aur print logic niche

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
    size_t end = line.find(")");
    string content = line.substr(start, end - start);

    // --- LOGIC 1: Comma handle karna (e.g., "Result: ", result) ---
    if (content.find(",") != string::npos) {
        size_t commaPos = content.find(",");
        string p1 = content.substr(0, commaPos);
        string p2 = content.substr(commaPos + 1);

        // Dono parts ko clean aur print karne ka shortcut
        auto printPart = [&](string p) {
            // Agar quotes hain toh seedha print
            size_t fQuotes = p.find("\"");
            size_t lQuotes = p.find_last_of("\"");
            if (fQuotes != string::npos && lQuotes != string::npos) {
                cout << p.substr(fQuotes + 1, lQuotes - fQuotes - 1);
            } 
            // Agar variable hai toh diary se nikaalo
            else {
                string v = clean(p);
                if (diary.count(v)) cout << diary[v];
            }
        };

        printPart(p1);
        cout << " "; // Beech ka space
        printPart(p2);
        cout << endl;
    }
    // --- LOGIC 2: Direct Math handle karna (e.g., a + b) ---
    else if (content.find("+") != string::npos || content.find("-") != string::npos || 
             content.find("*") != string::npos || content.find("/") != string::npos) {
        
        char op = (content.find("+") != string::npos) ? '+' : 
                  (content.find("-") != string::npos) ? '-' : 
                  (content.find("*") != string::npos) ? '*' : '/';

        size_t opPos = content.find(op);
        string v1 = clean(content.substr(0, opPos));
        string v2 = clean(content.substr(opPos + 1));

        if (diary.count(v1) && diary.count(v2)) {
            int val1 = stoi(diary[v1]);
            int val2 = stoi(diary[v2]);
            if (op == '+') cout << val1 + val2 << endl;
            else if (op == '-') cout << val1 - val2 << endl;
            else if (op == '*') cout << val1 * val2 << endl;
            else if (op == '/') cout << (val2 != 0 ? val1 / val2 : 0) << endl;
        }
    }
    // --- LOGIC 3: Simple Variable ya String (e.g., "Hi" ya varName) ---
    else {
        if (content.find("\"") != string::npos) {
            size_t f = content.find("\"") + 1;
            size_t l = content.find_last_of("\"");
            cout << content.substr(f, l - f) << endl;
        } else {
            string v = clean(content);
            if (diary.count(v)) cout << diary[v] << endl;
            else cout << "Error: " << v << " not found!" << endl;
        }
    }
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
