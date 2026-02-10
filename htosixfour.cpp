#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;
class hexTo{
    private:
    vector<string> hexstring={};
    vector<unsigned char> byter = {};
    public:
    int hexDec(char c){
        if(c >= '0' && c <='9'){
            return c- '0';
        }else if(c >= 'A' && c <='F'){
            return c -'A' +10;
        }else if(c >= 'a' && c <='f'){
            return c -'a' +10;
        }
        return -1;
    }
    void hexConv(string& words){
        for(int i=0; i < words.size(); i=i+2){
            if( i + 1 < words.size()){
                string c = words.substr(i, 2);
                hexstring.push_back(c);
                char highChr = c[0];
                char lowChr = c[1];
            
                int highNibble = hexDec(highChr);
                int lowNibble = hexDec(lowChr);
                unsigned char byte = (highNibble << 4) | lowNibble;
                byter.push_back(byte);
            }
        }
        for(unsigned char b : byter){
            cout << hex << (int)b << " ";
        }
        cout << endl;
    }
    void basesixfour(){
        string base64;
        const string base64Table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        for(int i = 0; i < byter.size(); i+=3){
            unsigned char b1 = byter.at(i);
            unsigned char b2 = (i+1 < byter.size()) ? byter.at(i+1) : 0;
            unsigned char b3 = (i+2 < byter.size()) ? byter.at(i+2) : 0;

            unsigned int t4bit = (b1 << 16) | (b2 << 8) | b3;

            unsigned char g1 = (t4bit >> 18) & 0x3F;
            unsigned char g2 = (t4bit >> 12) & 0x3F;
            unsigned char g3 = (t4bit >> 6)  & 0x3F;
            unsigned char g4 = t4bit & 0x3F;


            base64 += base64Table[g1];
            base64 += base64Table[g2];
            base64 += base64Table[g3];
            base64 += base64Table[g4];
        }
        cout <<base64;
    }

};


int main(){
    hexTo stuff;
    string words = "49276d206b696c6c696e6720796f757220627261696e206c696b65206120706f69736f6e6f7573206d757368726f6f6d";
    stuff.hexConv(words);
    stuff.basesixfour();
}

