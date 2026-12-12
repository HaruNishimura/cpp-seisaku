#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>

using namespace std;

//usage表示
void print_usage() {
    cerr << "usage: wordstat FILE [-n N]" << endl;;
}
//入力値が正しいか判定する関数
bool parse_args(int argc, char* argv[], string& file_name, int& n){
    //出現数何位まで表示するか(初期値 = 10)
    int parsed_n = 10;
    //入力ファイルが幾つ存在するか。
    int file_cnt = 0;
    //オプションが幾つ存在するか。
    int option_cnt = 0;
    //ファイル名
    string parsed_file;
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
                    parsed_n = stoi(next_arg,&pos);
                    //文字などを含んでいる場合は例外をなげる。
                    if(pos != next_arg.size()) throw invalid_argument("無効な値を含んだ引数です。");
                    //Nが１以下の場合も例外
                    if(parsed_n < 1) throw invalid_argument("無効な値です。");
                    //オプションの数をカウント
                    option_cnt++;
                }catch(exception& e){
                    return false;
                }
            }else return false;
            
        }
        //オプションでないなら、ファイル名として扱う。
        else{
            parsed_file = arg;
            file_cnt++;
        }
    }
    //入力ファイルが一つで、オプションが１以下か
    if(file_cnt == 1 && option_cnt <= 1){
        file_name = parsed_file;
        n = parsed_n;
        return true;
    }else{
        return false;
    }
}

//文字数、単語数、行数などを持つ構造体
struct Stats
{
    long long lines = 0;
    long long chars = 0;
    long long words = 0;
    map<string,int> freq;
};

//Statsをカウントする。関数。
Stats count_file(ifstream& fin){
    //集計データを定義
    long long lines = 0;
    long long chars = 0;
    long long words = 0;
    map<string,int> freq;

    //temp文字
    char c;
    string word;

    //単語を確定する処理
    auto word_register = [&word,&freq,&words]{
        if(word.size() > 0){
            words++;
            freq[word]++;
            word = "";
        }
    };

    while(fin.get(c)){
        chars++;
        //改行文字なら、行数加算
        if(c == '\n') lines++;
        //小文字ならそのまま加算。
        if('a' <= c && c <= 'z') word += c;
        //大文字なら変換して加算
        else if('A' <= c && c <= 'Z') word += c+('a'-'A');
        //アルファベット以外なら現在のwordで文字を確定
        else word_register();
    }
    //未登録のwordがあれば登録
    word_register();
    //構造体を作って返す。
    return {lines,chars,words,freq};
}

//単語のリストを並べ替えて、出現回数が多い順にする。
vector<pair<string, int>> top_words(const map<string, int>&freq, int n){
    //mapをvectorに詰め替える、sortするため
    vector<pair<string,int>> temp_v;
    for(auto it = freq.begin(); it != freq.end();it++){
        temp_v.push_back({it->first,it->second});
    }
    //登場回数を元に降順にソート、同じ場合は辞書順で小さい方を上にする。
    sort(temp_v.begin(),temp_v.end(),[](const pair<string,int>& a, const pair<string,int>& b){
        //等しいなら辞書順で小さい方を前に
        if(a.second == b.second){
            return a.first < b.first;
        }else{
            return a.second > b.second;
        }
    });
    //上位N個分をリザルトコンテナに入れて返す
    vector<pair<string,int>> result;
    for(size_t i = 0; i < static_cast<size_t>(n) && i < temp_v.size(); i++){
        result.push_back(temp_v[i]);
    }
    return result;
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

    Stats result = count_file(fin);
    //出現回数の上位N単語を取得する
    auto ranking= top_words(result.freq,N);

    cout << "lines: " << result.lines << endl;
    cout << "chars: " << result.chars << endl;
    cout << "words: " << result.words << endl;
    //上位N文字を表示する。
    cout << "top " << N << ":" << endl;
    //top_words の型は、vector<pair<string,int>>
    for(auto word : ranking){
        cout << word.first << " " << word.second << endl;
    }
    return 0;
}
