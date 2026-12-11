#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>

using namespace std;

//usage表示
void print_usage() {
    cerr << "usage: wordstat FILE [-n N]" << endl;;
}
//入力ちが正しいか判定する関数
bool parse_args(int argc, char* argv[], string& file_name, int& n){
    //最終的な出力
    bool is_usage = true;
    //出現数何位まで表示するか(初期値 = 10)
    int _N = 10;
    //入力ファイルが幾つ存在するか。
    int file_cnt = 0;
    //オプションが幾つ存在するか。
    int option_cnt = 0;
    //ファイル名
    string _file_name;
    //全ての引数を走査
    for(int i = 1; i < argc; i++){
        //入力をstringで受け取る。
        string arg = argv[i];
        //オプションであるかどうかを判定。
        if(arg[0] == '-'){
            //もし-nなら、有効な設定なので、次の引数を値として読み込む
            if(i+1 < argc && arg == "-n"){
                //i+1を数値に変換する。数字でない場合にエラーが発生する。
                try{
                    string next_arg = argv[++i];
                    size_t pos;
                    _N = stoi(next_arg,&pos);
                    //文字などを含んでいる場合は例外をなげる。
                    if(pos != next_arg.size()) throw invalid_argument("無効な値を含んだ引数です。");
                    //Nが１以下の場合も例外
                    if(_N < 1) throw invalid_argument("無効な値です。");
                    //オプションの数をカウント
                    option_cnt++;
                }catch(exception& e){
                    return false;
                }
            }else return false;
            
        }
        //オプションでないなら、ファイル名として扱う。
        else{
            _file_name = arg;
            file_cnt++;
        }
    }
    //入力ファイルが一つで、オプションが１以下か
    if(file_cnt == 1 && option_cnt <= 1){
        file_name = _file_name;
        n = _N;
        return true;
    }else{
        return false;
    }
}

int main(int argc, char* argv[]) {
    int N = 10;
    string file_name;

    if(!parse_args(argc,argv,file_name,N)) {
        print_usage();
        return 1;
    }
    //ファイルを開く、できなかったらエラー
    ifstream fin(file_name);
    if(!fin) {
        cerr << "error: cannot open " << file_name << endl;
        return 1;
    }

    //文字数と、行数、単語数をカウントする。
    int chars = 0, lines = 0, words = 0;
    //tempの文字
    char c;
    //tempの単語
    string word;
    //単語の出現回数記録map
    map<string,int> dict;
    while(fin.get(c)){
        chars++;
        //改行なら行数をカウント
        if(c == '\n') lines++;
        //小文字なら、そのまま、単語に足す
        if('a' <= c && c <= 'z') word += c;
        //大文字なら小文字に変換して、足す
        //'A'と'a'コードの差を足すことで、大文字を小文字に変換できる。
        else if('A' <= c && c <= 'Z') word += c + ('a' - 'A');
        //どちらでもなくかつwordが空でない、現在の単語を辞書に登録して、wordをクリア
        else if(word.size() > 0) {
            dict[word]++;
            words++;
            word = "";
        }
    }
    if(word.size() > 0){
        dict[word]++;
        words++;
        word = "";    
    }
    cout << "lines: " << lines << endl;
    cout << "chars: " << chars << endl;
    cout << "words: " << words << endl;
    return 0;
}
