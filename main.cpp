#include <iomanip>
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
// ---------------YÊU CẦU 5----------------
void chuanhoa(float table[100][20], float a[100][20], int row, int col){
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            if(table[i][j] < 0)
                a[i][j] = 0;
            else if(table[i][j] > 10)
                a[i][j] = 10;
            else
                a[i][j] = table[i][j];
        }
    }
}
void ghifilesauchuanhoa(string name, float b[100][20], int row, int col){
    ofstream file(name);
    file<<row<<" "<<col<<endl;
    // ghi dữ liệu vào file
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            file<<b[i][j]<<" ";
        }
        file<<endl;
    }
    file.close();
}
// ---------------YÊU CẦU 6----------------
void tbhs(float table[100][20], float hs[100], int row, int col){
    for(int i=0;i<row;i++){
        float sum=0;//tạo biến tính tổng
        for(int j=0;j<col;j++){
            sum+=table[i][j];// chia lấy trung bình
        }
        hs[i]=sum/col;
    }
}

void tbmh(float table[100][20], float monhoc[20], int row, int col){
    for(int j=0;j<col;j++){
        float sum=0;
        for(int i=0;i<row;i++){
            sum+=table[i][j];
        }
        monhoc[j]=sum/row;
    }
}

void vietreportdep(string name,float table[100][20],float hs[100],float monhoc[20],int row,int col){
    // Mở file để ghi báo cáo
    ofstream file(name);

    // Định dạng số thực: luôn có 2 chữ số sau dấu phẩy
    file << fixed << setprecision(2);

    file << "CLASS SCORE REPORT" << endl;
    file << "------------------------------------------------------------" << endl;

    // In cột đầu tiên: Student (độ rộng 12 ký tự)
    file << setw(12) << "Student";

    // In tiêu đề các môn S1, S2, S3,... tùy theo số cột
    for(int j = 0; j < col; j++){
        file << setw(8) << "S" + to_string(j+1);
    }

    // In cột trung bình học sinh
    file << setw(8) << "Avg" << endl;
    file << "------------------------------------------------------------" << endl;
    // ===== IN DỮ LIỆU TỪNG SINH VIÊN =====
    for(int i = 0; i < row; i++){
        // In tên sinh viên (Student 1, Student 2,...)
        file << setw(12) << "Student " + to_string(i+1);
        // In điểm từng môn của sinh viên i
        for(int j = 0; j < col; j++){
            file << setw(8) << table[i][j];
        }

        // In trung bình của sinh viên i (đã tính trước và lưu trong hs[])
        file << setw(8) << hs[i];
        file << endl;
    }
    file << "------------------------------------------------------------" << endl;
    file << setw(12) << "Avg(subj)";
    float diemTrungBinhLop = 0;
    // In trung bình từng môn (đã tính trước và lưu trong monhoc[])
    for(int j = 0; j < col; j++){
        file << setw(8) << monhoc[j];
    }
    // Tính trung bình cả lớp bằng cách cộng tất cả trung bình học sinh
    for(int i = 0; i < row; i++){
        diemTrungBinhLop += hs[i];
    }
    // Chia cho số sinh viên
    diemTrungBinhLop /= row;
    // In trung bình lớp
    file << setw(8) << diemTrungBinhLop << endl;
    file.close();
}
//Yêu cầu 2
float rounded(float &val){    // chỉ hiển thị các số sau 2 dấu phẩy
   return round(val*100)/100;
}
void printavg(float table[100][20], float hs[100], int row,int col){ //ghi trung bình học sinh ra file
    ofstream file("avg_student.txt ");
    tbhs(table,hs,row,col);
    for(int i=0; i<row; i++){
        hs[i]=rounded(hs[i]);
        string line= "Student "+to_string(i+1)+": ";
        file <<line<<hs[i]<<endl;
    }
    file.close();
}
//mở rộng số 1
float avgclass(float hs[100],int row){
    for(int i=0; i<row; i++){
        if(i==0){
            continue;
        }
        else{
            hs[0]+=hs[i];
        }
    }
    return hs[0]/row;
}
//mở rộng số 3
void sapxepGiam(float table[100][20], float hs[100], int row, int col){
    for(int i = 0; i < row - 1; i++){
        for(int j = i + 1; j < row; j++){

            // Nếu trung bình sinh viên i nhỏ hơn j thì đổi chỗ
            if(hs[i] < hs[j]){

                // Đổi trung bình
                float temp = hs[i];
                hs[i] = hs[j];
                hs[j] = temp;

                // Đổi cả dòng điểm tương ứng
                for(int k = 0; k < col; k++){
                    float tmp = table[i][k];
                    table[i][k] = table[j][k];
                    table[j][k] = tmp;
                }
            }
        }
    }
}

//mở rộng số 4
int demGioi(float hs[100], int row){
    int dem = 0;

    for(int i = 0; i < row; i++){
        if(hs[i] >= 8.0){
            dem++;
        }
    }

    return dem;
}
//yêu cầu 3
void diemtrungbinhmon(float table[100][20], float monhoc[20], int row, int col){
    tbmh(table,monhoc,row,col);
    ofstream out("avg_subject.txt");
        if(!out){
            cout<<"Error mo file";
            return;
        }
    for(int j=0; j<col; j++){
       out<<"Subject "<<j+1<<": "<<rounded(monhoc[j])<<endl;
    }
    out.close();
}
// yêu cầu 4
void timtop(float table[100][20],float hs[100], int row, int col){
    ofstream top("top.txt");
    if(!top){
        cout<<"Error";
        return;
    }
    tbhs(table,hs,row,col);
    float max=hs[0];
    for(int i=1;i<row;i++){
        if(hs[i]>max){
            max=hs[i];
        }
    }

    top<<"Top student score: "<<max<<endl;

    int stt=1;

    for(int i=0;i<row;i++){
        if(hs[i]==max){
            top<<stt<<". Student "<<i+1<<": ";
            for(int j=0;j<col;j++){
                top<<table[i][j]<<" ";
            }
            top<<endl;
            stt++;
        }
    }

    top.close();
}
//mở rộng 2
void xeploai(float table[100][20], float hs[100], int row, int col){
    ofstream out("rank.txt");
    if(!out){
        cout<<"Error";
        return;
    }
    tbhs(table,hs,row,col);
    for(int i=0;i<row;i++){
        
        out<<"Student "<<i+1<<": "<<hs[i]<<" - ";

        if(hs[i]>=8)
            out<<"Gioi";
        else if(hs[i]>=6.5)
            out<<"Kha";
        else if(hs[i]>=5)
            out<<"Trung binh";
        else
            out<<"Yeu";

        out<<endl;
    }

    out.close();
}

int main(){
    int row, col;

    float table[100][20] = {NAN};
    float a[100][20];
    float hs[100];
    float monhoc[20];

    string input = "scores.txt";
    readfile(input, table, row, col);

    int chon;

    do{
        cout << "\n===== MENU =====\n";
        cout << "1. In bang diem\n";
        cout << "2. Tinh diem trung binh tung sinh vien va ghi file\n"; //yêu cầu 2 trong đề là tính điểm trung bình rồi in file
        cout << "3. Tinh diem trung binh tung mon va ghi file\n";
        cout << "4. Tim hoc sinh co diem trung binh cao nhat\n";
        cout << "5. Chuan hoa diem ve khoang [0,10]\n";
        cout << "6. Tinh trung binh va ghi report\n";
        cout << "Phan mo rong: \n";
        cout << "7. Tinh diem trung binh toan lop\n";
        cout << "8. Xep loai sinh vien\n";
        cout << "9. Sap xep sinh vien giam dan theo TB\n";
        cout << "10. Dem so sinh vien >= 8.0\n";
        
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> chon;

        switch(chon){

            case 1:
                printtable(table, row, col);
                break;
            case 2:
                printavg(table,hs,row,col);
                cout <<"Da ghi trung binh mon hoc sinh vien";
                break;
            case 3:
                diemtrungbinhmon(table,monhoc,row,col);
                break;
            case 4:
                timtop(table,hs,row,col);
                cout <<"Da tim ra sinh vien top";
                break;
            case 5:
                chuanhoa(table, a, row, col);
                ghifilesauchuanhoa("sau_chuanhoa.txt", a, row, col);
                cout << "Da chuan hoa va ghi file!\n";
                break;

            case 6:
                tbhs(table, hs, row, col);
                tbmh(table, monhoc, row, col);
                vietreportdep("report.txt", table, hs, monhoc, row, col);
                cout << "Da ghi bao cao!\n";
                break;
            case 7:
                tbhs(table,hs,row,col);
                cout<<"Diem trung binh ca lop"<<avgclass(hs,row);
                break;
            case 8:
                xeploai(table,hs,row,col);
                cout <<"Da xep loai sinh vien";
                break;
            case 9:
                tbhs(table, hs, row, col);
                sapxepGiam(table, hs, row, col);
                cout << "Da sap xep giam dan theo TB!\n";
                break;

            case 10:
                tbhs(table, hs, row, col);
                cout << "So sinh vien >= 8.0: "
                     << demGioi(hs, row) << endl;
                break;

            case 0:
                cout << "Thoat chuong trinh!\n";
                break;

            default:
                cout << "Lua chon khong hop le!\n";
        }

    }while(chon != 0);

    return 0;
}
