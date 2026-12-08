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

int main(int argc, char* argv[]) {
    //出現数何位まで表示するか
    int N = 10;
    //入力ファイルが幾つ存在するか。
    int file_cnt = 0;
    //入力ファイルの名前
    string file_name = "";
    //オプションが幾つ存在するか。
    int option_cnt = 0;
    //正しい入力であるか
    bool is_usage = true;
    //全てのargを走査。
    for(int i = 1; i < argc; i++){
        string arg = argv[i];
        //オプションであるかどうかを調べる。
        if(arg[0] == '-'){
            //オプションが-nなら有効なオプションとして受け付ける。
            if(arg == "-n" && i+1 < argc && option_cnt < 1){
                try{
                    size_t pos;
                    string next_arg = argv[++i];
                    N = stoi(next_arg,&pos);
                    //読めた文字数と、引数の文字数が一致しない場合、無効な値である。
                    if(next_arg.size() != pos) throw invalid_argument("無効な値を含んでいます。");
                    //Nが１より小さい場合は無効な値とする。
                    if(N < 1) throw invalid_argument("1以上の値を入力してください");
                    option_cnt++;
                }catch(exception& e){
                    //cerr << e.what() << endl;
                    print_usage();
                    return 1;
                }
            }
            else {
                is_usage = false;
                break;
            }
        }else{
            //オプションでないなら、ファイルとして扱う。
            file_cnt++;
            file_name = arg;
        }
    }
    //入力ファイルが一つで、Usegeを満たしているか判定する。
    if(!is_usage || file_cnt != 1){
        print_usage();
        return 1;
    }
    //ファイルを開く、できなかったらエラー
    ifstream fin(file_name);
    if(!fin) {
        cerr << "error: cannot open " << file_name << endl;
        return 1;
    }

    //文字数と、行数をカウントする。
    //行数は最低で１行から
    int chars = 0, lines = 0;
    //tempの文字
    char c;
    while(fin.get(c)){
        chars++;
        //改行なら行数をカウント
        if(c == '\n') lines++;
    }
    cout << "lines: " << lines << endl;
    cout << "chars: " << chars << endl;

    return 0;
}
