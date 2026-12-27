#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
namespace fs = std::filesystem;

struct Command { string op, a, b, file; int line; };
class Translator {
    ofstream out;
    bool full, bootstrap;
    string filePrefix, currentFunction;
    int labelId=0;
    void emit(const string& s){ out << s << '\n'; }
    void pushD(){ emit("@SP\nA=M\nM=D\n@SP\nM=M+1"); }
    void popToD(){ emit("@SP\nAM=M-1\nD=M"); }
    string unique(const string& stem){return "__"+stem+"."+to_string(labelId++);}
    string scoped(const string& label){return currentFunction.empty()?filePrefix+"$"+label:currentFunction+"$"+label;}
    void arithmetic(const string& op){
        if(op=="neg"||op=="not") {emit("@SP\nA=M-1\nM="+string(op=="neg"?"-M":"!M"));return;}
        if(op=="add"||op=="sub"||op=="and"||op=="or") {emit("@SP\nAM=M-1\nD=M\nA=A-1\nM="+string(op=="add"?"D+M":op=="sub"?"M-D":op=="and"?"D&M":"D|M"));return;}
        string yes=unique("TRUE"), end=unique("CMPEND");
        emit("@SP\nAM=M-1\nD=M\nA=A-1\nD=M-D\n@"+yes+"\nD;"+string(op=="eq"?"JEQ":op=="gt"?"JGT":"JLT")+"\n@SP\nA=M-1\nM=0\n@"+end+"\n0;JMP\n("+yes+")\n@SP\nA=M-1\nM=-1\n("+end+")");
    }
    void pushPop(const Command& c){
        string seg=c.a; int index=stoi(c.b);
        if(c.op=="push"){
            if(seg=="constant"){emit("@"+to_string(index)+"\nD=A");pushD();return;}
            if(seg=="static"){emit("@"+filePrefix+"."+to_string(index)+"\nD=M");pushD();return;}
            if(seg=="pointer"||seg=="temp") {int addr=(seg=="pointer"?3:5)+index;emit("@"+to_string(addr)+"\nD=M");pushD();return;}
            string base=seg=="local"?"LCL":seg=="argument"?"ARG":seg=="this"?"THIS":"THAT";
            emit("@"+base+"\nD=M\n@"+to_string(index)+"\nA=D+A\nD=M");pushD();
        }else{
            if(seg=="static"){popToD();emit("@"+filePrefix+"."+to_string(index)+"\nM=D");return;}
            if(seg=="pointer"||seg=="temp"){popToD();emit("@"+to_string((seg=="pointer"?3:5)+index)+"\nM=D");return;}
            string base=seg=="local"?"LCL":seg=="argument"?"ARG":seg=="this"?"THIS":"THAT";
            emit("@"+base+"\nD=M\n@"+to_string(index)+"\nD=D+A\n@R13\nM=D");popToD();emit("@R13\nA=M\nM=D");
        }
    }
    void call(const string& name,int n){
        string ret=unique("RET");
        emit("@"+ret+"\nD=A");pushD();
        for(const string reg:{"LCL","ARG","THIS","THAT"}){emit("@"+reg+"\nD=M");pushD();}
        emit("@SP\nD=M\n@"+to_string(n+5)+"\nD=D-A\n@ARG\nM=D\n@SP\nD=M\n@LCL\nM=D\n@"+name+"\n0;JMP\n("+ret+")");
    }
    void ret(){
        emit("@LCL\nD=M\n@R13\nM=D\n@5\nA=D-A\nD=M\n@R14\nM=D");
        popToD();emit("@ARG\nA=M\nM=D\n@ARG\nD=M+1\n@SP\nM=D");
        for(const string reg:{"THAT","THIS","ARG","LCL"})emit("@R13\nAM=M-1\nD=M\n@"+reg+"\nM=D");
        emit("@R14\nA=M\n0;JMP");
    }
public:
    Translator(const fs::path& output,bool fullMode,bool withBootstrap):out(output),full(fullMode),bootstrap(withBootstrap){if(!out)throw runtime_error("cannot create output");}
    void start(){if(bootstrap){emit("@256\nD=A\n@SP\nM=D");call("Sys.init",0);}}
    void setFile(const string& f){filePrefix=fs::path(f).stem().string();currentFunction.clear();}
    void translate(const Command& c){
        const string& op=c.op;
        if(op=="push"||op=="pop"){pushPop(c);return;}
        if(op=="add"||op=="sub"||op=="neg"||op=="eq"||op=="gt"||op=="lt"||op=="and"||op=="or"||op=="not"){arithmetic(op);return;}
        if(!full)throw runtime_error("Project 7 supports arithmetic and memory access commands only");
        if(op=="label"){emit("("+scoped(c.a)+")");return;}
        if(op=="goto"){emit("@"+scoped(c.a)+"\n0;JMP");return;}
        if(op=="if-goto"){popToD();emit("@"+scoped(c.a)+"\nD;JNE");return;}
        if(op=="function"){
            currentFunction=c.a;int n=stoi(c.b);emit("("+currentFunction+")");
            for(int i=0;i<n;++i){emit("D=0");pushD();}return;
        }
        if(op=="call"){call(c.a,stoi(c.b));return;}
        if(op=="return"){ret();return;}
        throw runtime_error("unsupported VM command: "+op);
    }
};

static vector<Command> parse(const fs::path& path){ifstream in(path);if(!in)throw runtime_error("cannot open "+path.string());vector<Command> v;string line;int n=0;string file=path.stem().string();
    while(getline(in,line)){++n;auto pos=line.find("//");if(pos!=string::npos)line.erase(pos);istringstream ss(line);vector<string> t;string x;while(ss>>x)t.push_back(x);if(t.empty())continue;Command c{t[0],"","",file,n};if(t.size()>1)c.a=t[1];if(t.size()>2)c.b=t[2];if(c.op=="push"||c.op=="pop"||c.op=="function"||c.op=="call"){if(t.size()!=3)throw runtime_error(path.string()+":"+to_string(n)+": expected 3 fields");}else if(c.op=="label"||c.op=="goto"||c.op=="if-goto"){if(t.size()!=2)throw runtime_error(path.string()+":"+to_string(n)+": expected 2 fields");}else if(t.size()!=1)throw runtime_error(path.string()+":"+to_string(n)+": unexpected fields");v.push_back(c);}
    return v;
}
int main(int argc,char** argv){try{
    bool full=true,boot=true;fs::path input;
    for(int i=1;i<argc;++i){string a=argv[i];if(a=="--project7"){full=false;boot=false;}else if(a=="--no-bootstrap")boot=false;else if(!input.empty())throw runtime_error("usage: VMTranslator [--project7|--no-bootstrap] <file.vm|directory>");else input=a;}
    if(input.empty())throw runtime_error("usage: VMTranslator [--project7|--no-bootstrap] <file.vm|directory>");
    vector<fs::path> files;if(fs::is_directory(input)){for(auto& e:fs::directory_iterator(input))if(e.is_regular_file()&&e.path().extension()==".vm")files.push_back(e.path());sort(files.begin(),files.end());}else if(input.extension()==".vm")files.push_back(input);else throw runtime_error("input must be a .vm file or directory");
    if(files.empty())throw runtime_error("no .vm files found");
    fs::path output;
    if(fs::is_directory(input)) output=input/(input.filename().string()+".asm");
    else {output=input;output.replace_extension(".asm");}
    Translator t(output,full,boot);t.start();for(const auto& f:files){t.setFile(f.string());for(const auto& c:parse(f))t.translate(c);}cout<<"Wrote "<<output<<"\n";
}catch(const exception& e){cerr<<"VMTranslator: "<<e.what()<<'\n';return 1;}return 0;}
