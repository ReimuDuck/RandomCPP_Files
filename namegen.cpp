#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;
class codeAlloc{
    public:
    string name;
    vector<int> cnum= {};
    int charToNum(char c) {
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 1;

    if (c >= 'a' && c <= 'z')
        return c - 'a' + 27;

    return -1;
    }
    void input(){
        cnum.clear();
        cout << "Enter your name: ";
        cin >> name;
        for(char c: name){
            cnum.push_back(charToNum(c));
        }
    }

};

class namePicks{
    public:
    vector<string> syllable = {"al","an","ar","ben","ber","cal","dan","del","el","en","er",
    "fin","gar","hal","ian","jen","kel","rius","lor","mar","nel",
    "nor","ol","or","per","ren","sal","ser","tan","ter","val",
    "vin","wil","zor","ad","el","ia","io","is","on","os","ur",
    "el","am","is","ar","na","le","ra","mi","ta","sa","bar"};
    codeAlloc all;
    string result = "";
    string numberToSyllable(int num) {
        int index = (num - 1) % syllable.size(); // uses received number
        return syllable[index];
    }
    void nameGenerator(){
        all.input();
        result = "";
        for (int num : all.cnum) {
            
            result += numberToSyllable(num);
            if (result.size() > 10)
                result = result.substr(0, 10);
            
        }
        if (!result.empty()) {
            result[0] = toupper(result[0]); // capitalize first character
        }
        cout << result <<endl;
        
    }
};

int main(){
    namePicks nmPk;
    char choice;
    do {
        nmPk.nameGenerator();  // generate a new name

        cout << "Generate another name? (y/n): ";
        cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    cout << "Done!" << endl;
    
    return 0;
}