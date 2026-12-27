#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
namespace fs = std::filesystem;

enum class Kind { Keyword, Symbol, Identifier, Integer, String };
struct Token { Kind kind; string value; int line; };
static const set<string> keywords={"class","constructor","function","method","field","static","var","int","char","boolean","void","true","false","null","this","let","do","if","else","while","return"};
static const set<char> symbols={'{','}','(',')','[',']','.',',',';','+','-','*','/','&','|','<','>','=','~'};
static string xmlEscape(const string& s){string r;for(char c:s){if(c=='<')r+="&lt;";else if(c=='>')r+="&gt;";else if(c=='&')r+="&amp;";else if(c=='\"')r+="&quot;";else r+=c;}return r;}
static string kindName(Kind k){switch(k){case Kind::Keyword:return "keyword";case Kind::Symbol:return "symbol";case Kind::Identifier:return "identifier";case Kind::Integer:return "integerConstant";case Kind::String:return "stringConstant";}return "";}
static vector<Token> tokenize(const string& src){vector<Token> t;size_t i=0;int line=1;while(i<src.size()){
    char c=src[i];if(c=='\n'){++line;++i;continue;}if(isspace((unsigned char)c)){++i;continue;}
    if(c=='/'&&i+1<src.size()&&src[i+1]=='/'){while(i<src.size()&&src[i]!='\n')++i;continue;}
    if(c=='/'&&i+1<src.size()&&src[i+1]=='*'){i+=2;bool done=false;while(i<src.size()){if(src[i]=='\n')++line;if(src[i]=='*'&&i+1<src.size()&&src[i+1]=='/'){i+=2;done=true;break;}++i;}if(!done)throw runtime_error("unterminated block comment");continue;}
    if(c=='"'){int start=line;++i;string s;while(i<src.size()&&src[i]!='"'){if(src[i]=='\n')throw runtime_error("newline in string at line "+to_string(start));s+=src[i++];}if(i==src.size())throw runtime_error("unterminated string at line "+to_string(start));++i;t.push_back({Kind::String,s,start});continue;}
    if(symbols.count(c)){t.push_back({Kind::Symbol,string(1,c),line});++i;continue;}
    if(isdigit((unsigned char)c)){int start=line;string s;while(i<src.size()&&isdigit((unsigned char)src[i]))s+=src[i++];long n=stol(s);if(n>32767)throw runtime_error("integer constant out of range at line "+to_string(start));t.push_back({Kind::Integer,s,start});continue;}
    if(isalpha((unsigned char)c)||c=='_'){int start=line;string s;while(i<src.size()&&(isalnum((unsigned char)src[i])||src[i]=='_'))s+=src[i++];t.push_back({keywords.count(s)?Kind::Keyword:Kind::Identifier,s,start});continue;}
    throw runtime_error("invalid character at line "+to_string(line));
}return t;}
struct Symbol {string type,kind;int index;};
class Parser {
    vector<Token> ts;size_t p=0;bool vmMode;ostringstream xml,vm;int depth=0,label=0;string className,subKind;
    map<string,Symbol> classSymbols,subSymbols;map<string,int> counts;
    const Token& cur()const{if(p>=ts.size())throw runtime_error("unexpected end of input");return ts[p];}
    bool is(const string& x)const{return p<ts.size()&&ts[p].value==x;}
    bool accept(const string& x){if(is(x)){eat();return true;}return false;}
    void indent(){for(int i=0;i<depth;++i)xml<<"  ";}
    void open(const string& n){if(!vmMode){indent();xml<<"<"<<n<<">\n";++depth;}}
    void close(const string& n){if(!vmMode){--depth;indent();xml<<"</"<<n<<">\n";}}
    Token eat(){Token x=cur();if(!vmMode){indent();xml<<"<"<<kindName(x.kind)<<"> "<<xmlEscape(x.value)<<" </"<<kindName(x.kind)<<">\n";}++p;return x;}
    Token expect(const string& x){if(!is(x))throw runtime_error("line "+to_string(cur().line)+": expected '"+x+"', got '"+cur().value+"'");return eat();}
    Token identifier(){if(cur().kind!=Kind::Identifier)throw runtime_error("line "+to_string(cur().line)+": expected identifier");return eat();}
    string type(){if(cur().kind==Kind::Identifier||is("int")||is("char")||is("boolean"))return eat().value;throw runtime_error("line "+to_string(cur().line)+": expected type");}
    void emit(const string& s){if(vmMode)vm<<s<<'\n';}
    void push(const string& seg,int i){emit("push "+seg+" "+to_string(i));}
    void pop(const string& seg,int i){emit("pop "+seg+" "+to_string(i));}
    void call(const string& name,int n){emit("call "+name+" "+to_string(n));}
    void define(const string& name,const string& t,const string& k,map<string,Symbol>& tab){if(tab.count(name))throw runtime_error("duplicate identifier: "+name);int idx=counts[k]++;tab[name]={t,k,idx};}
    Symbol lookup(const string& name){if(subSymbols.count(name))return subSymbols.at(name);if(classSymbols.count(name))return classSymbols.at(name);throw runtime_error("undefined identifier: "+name);}
    string segment(const Symbol& s){if(s.kind=="field")return "this";if(s.kind=="var")return "local";if(s.kind=="static")return "static";return "argument";}
    void pushVar(const string& name){Symbol s=lookup(name);push(segment(s),s.index);}
    void popVar(const string& name){Symbol s=lookup(name);pop(segment(s),s.index);}
    void compileClass(){open("class");expect("class");className=identifier().value;expect("{");while(is("static")||is("field"))classVarDec();while(is("constructor")||is("function")||is("method"))subroutine();expect("}");close("class");if(p!=ts.size())throw runtime_error("trailing tokens after class");}
    void classVarDec(){open("classVarDec");string k=eat().value;string t=type();Token n=identifier();define(n.value,t,k,classSymbols);while(accept(",")){n=identifier();define(n.value,t,k,classSymbols);}expect(";");close("classVarDec");}
    void subroutine(){open("subroutineDec");subKind=eat().value;if(is("void"))eat();else type();string name=identifier().value;int fieldCount=counts["field"];subSymbols.clear();counts.clear();counts["field"]=fieldCount;if(subKind=="method"){counts["argument"]=1;subSymbols["this"]={className,"argument",0};}expect("(");open("parameterList");if(!is(")")){string t=type();string n=identifier().value;define(n,t,"argument",subSymbols);while(accept(",")){t=type();n=identifier().value;define(n,t,"argument",subSymbols);}}close("parameterList");expect(")");subroutineBody(name);close("subroutineDec");}
    void subroutineBody(const string& name){open("subroutineBody");expect("{");while(is("var"))varDec();if(vmMode){emit("function "+className+"."+name+" "+to_string(counts["var"]));if(subKind=="constructor"){push("constant",counts["field"]);call("Memory.alloc",1);pop("pointer",0);}else if(subKind=="method"){push("argument",0);pop("pointer",0);}}
        statements();expect("}");close("subroutineBody");}
    void varDec(){open("varDec");expect("var");string t=type();string n=identifier().value;define(n,t,"var",subSymbols);while(accept(",")){n=identifier().value;define(n,t,"var",subSymbols);}expect(";");close("varDec");}
    void statements(){open("statements");while(is("let")||is("if")||is("while")||is("do")||is("return")){if(is("let"))letStatement();else if(is("if"))ifStatement();else if(is("while"))whileStatement();else if(is("do"))doStatement();else returnStatement();}close("statements");}
    void letStatement(){open("letStatement");expect("let");string name=identifier().value;bool arr=accept("[");if(arr){pushVar(name);expression();expect("]");emit("add");}expect("=");expression();expect(";");if(arr){pop("temp",0);pop("pointer",1);push("temp",0);pop("that",0);}else popVar(name);close("letStatement");}
    void ifStatement(){open("ifStatement");expect("if");int id=label++;string yes="IF_TRUE"+to_string(id),no="IF_FALSE"+to_string(id),end="IF_END"+to_string(id);expect("(");expression();expect(")");emit("if-goto "+yes);emit("goto "+no);emit("label "+yes);expect("{");statements();expect("}");if(accept("else")){emit("goto "+end);emit("label "+no);expect("{");statements();expect("}");emit("label "+end);}else emit("label "+no);close("ifStatement");}
    void whileStatement(){open("whileStatement");expect("while");int id=label++;string start="WHILE_EXP"+to_string(id),end="WHILE_END"+to_string(id);emit("label "+start);expect("(");expression();expect(")");emit("not");emit("if-goto "+end);expect("{");statements();expect("}");emit("goto "+start);emit("label "+end);close("whileStatement");}
    void doStatement(){open("doStatement");expect("do");compileCall();expect(";");pop("temp",0);close("doStatement");}
    void returnStatement(){open("returnStatement");expect("return");if(is(";"))push("constant",0);else expression();expect(";");emit("return");close("returnStatement");}
    void expression(){open("expression");term();while(is("+")||is("-")||is("*")||is("/")||is("&")||is("|")||is("<")||is(">")||is("=")){string op=eat().value;term();string vmop=op=="+"?"add":op=="-"?"sub":op=="&"?"and":op=="|"?"or":op=="<"?"lt":op==">"?"gt":op=="="?"eq":"";if(op=="*"||op=="/")call(op=="*"?"Math.multiply":"Math.divide",2);else emit(vmop);}close("expression");}
    void term(){open("term");if(cur().kind==Kind::Integer){int n=stoi(eat().value);push("constant",n);}else if(cur().kind==Kind::String){string s=eat().value;push("constant",(int)s.size());call("String.new",1);pop("temp",0);for(unsigned char c:s){push("temp",0);push("constant",(int)c);call("String.appendChar",2);pop("temp",0);}push("temp",0);}
        else if(cur().kind==Kind::Keyword){string k=eat().value;if(k=="true"){push("constant",0);emit("not");}else if(k=="this")push("pointer",0);else push("constant",0);}
        else if(is("(")){eat();expression();expect(")");}
        else if(is("-")||is("~")){string u=eat().value;term();emit(u=="-"?"neg":"not");}
        else if(cur().kind==Kind::Identifier){Token id=eat();string name=id.value;if(accept("[")){pushVar(name);expression();expect("]");emit("add");pop("pointer",1);push("that",0);}else if(is("(")||is(".")){compileCallFrom(id);}else pushVar(name);}
        else {throw runtime_error("line "+to_string(cur().line)+": invalid term");}
        close("term");}
    int expressionList(){open("expressionList");int n=0;if(!is(")")){expression();++n;while(accept(",")){expression();++n;}}close("expressionList");return n;}
    void compileCallFrom(const Token& first){string target;int n=0;bool receiver=false;if(accept(".")){string second=identifier().value;target=first.value+"."+second;if(subSymbols.count(first.value)||classSymbols.count(first.value)){Symbol s=lookup(first.value);push(segment(s),s.index);receiver=true;target=s.type+"."+second;}}else{target=className+"."+first.value;if(subKind=="method"){push("pointer",0);receiver=true;}}expect("(");n=expressionList();expect(")");call(target,n+(receiver?1:0));}
    void compileCall(){Token first=identifier();compileCallFrom(first);}
public:
    Parser(vector<Token> tokens,bool vm):ts(std::move(tokens)),vmMode(vm){}
    pair<string,string> run(){compileClass();return {xml.str(),vm.str()};}
};
static string readFile(const fs::path& p){ifstream in(p);if(!in)throw runtime_error("cannot open "+p.string());ostringstream s;s<<in.rdbuf();return s.str();}
static string tokensXml(const vector<Token>& ts){ostringstream o;o<<"<tokens>\n";for(const auto&t:ts)o<<"  <"<<kindName(t.kind)<<"> "<<xmlEscape(t.value)<<" </"<<kindName(t.kind)<<">\n";o<<"</tokens>\n";return o.str();}
int main(int argc,char** argv){try{if(argc!=3|| (string(argv[1])!="--xml"&&string(argv[1])!="--vm")){cerr<<"Usage: JackCompiler --xml|--vm <file.jack|directory>\n";return 2;}bool vm=string(argv[1])=="--vm";fs::path input=argv[2];vector<fs::path> files;if(fs::is_directory(input)){for(auto&e:fs::directory_iterator(input))if(e.is_regular_file()&&e.path().extension()==".jack")files.push_back(e.path());sort(files.begin(),files.end());}else if(input.extension()==".jack")files.push_back(input);else throw runtime_error("input must be a .jack file or directory");for(const auto& f:files){auto ts=tokenize(readFile(f));Parser p(ts,vm);auto outputs=p.run();if(!vm){auto tokenPath=f.parent_path()/(f.stem().string()+"T.xml");ofstream(tokenPath)<<tokensXml(ts);auto xmlPath=f;xmlPath.replace_extension(".xml");ofstream(xmlPath)<<outputs.first;}else{auto vmPath=f;vmPath.replace_extension(".vm");ofstream out(vmPath);out<<outputs.second;if(!out)throw runtime_error("cannot write "+vmPath.string());}cout<<(vm?"compiled ":"parsed ")<<f<<'\n';}}catch(const exception&e){cerr<<"JackCompiler: "<<e.what()<<'\n';return 1;}return 0;}
