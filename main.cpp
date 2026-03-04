#include <cmath>
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
using namespace std;
bool checktable(float table[100][20],int row, int col){ //kiểm tra file
    for(int i=0; i<row; i++){
        for(int j=0; j<col; j++){
            if(isnan(table[i][j])){
                return false;
            }
        }
    }
    return true;
}
void readfile(string name, float table[100][20],int &row, int &col){ //đọc file, lấy số dòng và cột;
    ifstream file(name);
    if(!file.is_open()){
        cout<< "file không mở được";
        return;
    }
    //col: số sinh viên
    //row: số môn học
    int currow=0;
    string line;
    //stringstream ss để xuất giá trị vào biến
    stringstream ss;
    getline(file,line);
    ss<<line;
    ss>>row>>col;
    ss.clear();
    ss.str("");
    while (getline(file, line)) {
        ss<<line;
        for(int i=0; i<col; i++){
            ss>>table[currow][i];
        }
        currow++;
        ss.clear();
        ss.str("");
    }
    if(!checktable(table, row, col)){
        cout<<"file sai định dạng";
        return;
    }
    file.close();
}
void printtable(float table[100][20], int row, int col){    //in bảng
    for(int i=0; i<row; i++){
            for(int j=0; j<col; j++){
                cout<<table[i][j]<<" ";
            }
            cout<<endl;
        }
}
int main(){
    int row,col;
    // gán tất cả phần tử trong mảng là NAN để kiểm tra file có bị sai định dạng, thiếu hay không 
    float table[100] [20]={NAN};
    string input="scores.txt";
    readfile(input, table,row,col);
    printtable(table,row,col);
}