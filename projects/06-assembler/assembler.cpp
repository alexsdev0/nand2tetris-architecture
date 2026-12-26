#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

namespace {
const map<string, string> COMP = {
    {"0", "0101010"}, {"1", "0111111"}, {"-1", "0111010"},
    {"D", "0001100"}, {"A", "0110000"}, {"!D", "0001101"},
    {"!A", "0110001"}, {"-D", "0001111"}, {"-A", "0110011"},
    {"D+1", "0011111"}, {"A+1", "0110111"}, {"D-1", "0001110"},
    {"A-1", "0110010"}, {"D+A", "0000010"}, {"D-A", "0010011"},
    {"A-D", "0000111"}, {"D&A", "0000000"}, {"D|A", "0010101"},
    {"M", "1110000"}, {"!M", "1110001"}, {"-M", "1110011"},
    {"M+1", "1110111"}, {"M-1", "1110010"}, {"D+M", "1000010"},
    {"D-M", "1010011"}, {"M-D", "1000111"}, {"D&M", "1000000"},
    {"D|M", "1010101"}
};
const map<string, string> DEST = {
    {"", "000"}, {"M", "001"}, {"D", "010"}, {"MD", "011"},
    {"A", "100"}, {"AM", "101"}, {"AD", "110"}, {"AMD", "111"}
};
const map<string, string> JUMP = {
    {"", "000"}, {"JGT", "001"}, {"JEQ", "010"}, {"JGE", "011"},
    {"JLT", "100"}, {"JNE", "101"}, {"JLE", "110"}, {"JMP", "111"}
};

struct SourceLine {
    int number;
    string command;
};

string trimAndCompact(const string& input) {
    string withoutComment = input.substr(0, input.find("//"));
    string result;
    for (unsigned char ch : withoutComment) {
        if (!isspace(ch)) result += static_cast<char>(ch);
    }
    return result;
}

vector<SourceLine> readLines(const string& source) {
    ifstream in(source);
    if (!in) throw runtime_error("cannot open input file: " + source);
    vector<SourceLine> lines;
    string line;
    int number = 0;
    while (getline(in, line)) {
        ++number;
        string command = trimAndCompact(line);
        if (!command.empty()) lines.push_back({number, command});
    }
    return lines;
}

bool isNumber(const string& value) {
    if (value.empty()) return false;
    for (unsigned char ch : value) if (!isdigit(ch)) return false;
    return true;
}

string toBinary(int value) {
    string bits(16, '0');
    for (int i = 15; i >= 0; --i) {
        bits[i] = (value & 1) ? '1' : '0';
        value >>= 1;
    }
    return bits;
}

map<string, int> predefinedSymbols() {
    map<string, int> symbols = {
        {"SP", 0}, {"LCL", 1}, {"ARG", 2}, {"THIS", 3}, {"THAT", 4},
        {"SCREEN", 16384}, {"KBD", 24576}
    };
    for (int i = 0; i < 16; ++i) symbols["R" + to_string(i)] = i;
    return symbols;
}

vector<string> assemble(const vector<SourceLine>& lines) {
    auto symbols = predefinedSymbols();
    int romAddress = 0;

    // First pass: map labels to ROM instruction addresses.
    for (const auto& line : lines) {
        const string& command = line.command;
        if (command.front() == '(' && command.back() == ')') {
            string label = command.substr(1, command.size() - 2);
            if (label.empty() || symbols.count(label)) {
                throw runtime_error("line " + to_string(line.number) +
                                         ": invalid or duplicate label " + label);
            }
            symbols[label] = romAddress;
        } else {
            ++romAddress;
        }
    }

    // Second pass: encode instructions and allocate RAM for variables.
    vector<string> output;
    int nextVariableAddress = 16;
    for (const auto& line : lines) {
        const string& command = line.command;
        if (command.front() == '(' && command.back() == ')') continue;

        if (command.front() == '@') {
            string symbol = command.substr(1);
            int address;
            if (isNumber(symbol)) {
                try {
                    size_t consumed = 0;
                    address = stoi(symbol, &consumed);
                    if (consumed != symbol.size()) throw invalid_argument("number");
                } catch (...) {
                    throw runtime_error("line " + to_string(line.number) + ": invalid address");
                }
            } else if (symbols.count(symbol)) {
                address = symbols.at(symbol);
            } else {
                address = nextVariableAddress++;
                symbols[symbol] = address;
            }
            if (address < 0 || address > 32767) {
                throw runtime_error("line " + to_string(line.number) + ": address out of range");
            }
            output.push_back(toBinary(address));
            continue;
        }

        size_t semicolon = command.find(';');
        if (semicolon != string::npos && command.find(';', semicolon + 1) != string::npos)
            throw runtime_error("line " + to_string(line.number) + ": malformed C-instruction");
        string beforeJump = command.substr(0, semicolon);
        string jump = semicolon == string::npos ? "" : command.substr(semicolon + 1);
        size_t equals = beforeJump.find('=');
        if (equals != string::npos && beforeJump.find('=', equals + 1) != string::npos)
            throw runtime_error("line " + to_string(line.number) + ": malformed C-instruction");
        string dest = equals == string::npos ? "" : beforeJump.substr(0, equals);
        string comp = equals == string::npos ? beforeJump : beforeJump.substr(equals + 1);

        auto compIt = COMP.find(comp);
        auto destIt = DEST.find(dest);
        auto jumpIt = JUMP.find(jump);
        if (compIt == COMP.end()) throw runtime_error("line " + to_string(line.number) + ": unknown comp field " + comp);
        if (destIt == DEST.end()) throw runtime_error("line " + to_string(line.number) + ": unknown dest field " + dest);
        if (jumpIt == JUMP.end()) throw runtime_error("line " + to_string(line.number) + ": unknown jump field " + jump);
        output.push_back("111" + compIt->second + destIt->second + jumpIt->second);
    }
    return output;
}
} // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: assembler <input.asm>\n";
        return 2;
    }
    try {
        string inputPath = argv[1];
        auto lines = readLines(inputPath);
        auto words = assemble(lines);
        string outputPath = inputPath;
        size_t dot = outputPath.find_last_of('.');
        size_t slash = outputPath.find_last_of("/\\");
        if (dot != string::npos && (slash == string::npos || dot > slash)) outputPath.resize(dot);
        outputPath += ".hack";
        ofstream out(outputPath);
        if (!out) throw runtime_error("cannot write output file: " + outputPath);
        for (const auto& word : words) out << word << '\n';
        cout << "Wrote " << outputPath << '\n';
    } catch (const exception& error) {
        cerr << "assembler: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
