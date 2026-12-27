#include<iostream>
#include<fstream>
using namespace std;
string txt;
char ch;
fstream f("internship_applications",ios::in|ios::out|ios::app);

int input(){
    int key;
    cout<<"\n--------INTERNSHIP TRACKER--------"<<endl;
    cout<<"1.Add new application\n2.View all applications\n3.Search application\n4.Delete application\n5.Exit\n";
    cout<<"select the option: ";
    cin>>key;
    return key;
}

void add(){
    f<<"Application "<<endl<<endl;
    cout<<"Enter company name: ";
    cin>>txt;
    f<<"Company Name: "<<txt<<endl;
    cin.ignore();
    cout<<"Enter job role: ";
    getline(cin,txt);
    f<<"Job role: "<<txt<<endl;
    cout<<"Enter application date(dd-mm-yyyy): ";
     getline(cin,txt);
    f<<"Application Date: "<<txt<<endl;
    cout<<"enter status: ";
    cin>>txt;
    f<<"Status: "<<txt<<endl<<endl;
 cout<<"Applied Successfully!"<<endl<<endl;
}

void view(){
    f.clear();
    f.seekg(0,ios::beg);
    if(f.is_open()){
        while(f.get(ch)){
            cout<<ch;
        }
    }
    f.clear();
    f.seekp(0,ios::end);
}

void search(){
    string s;
    cout<<"Enter company name: ";
    cin>>s;
    f.clear();
    f.seekg(0,ios::beg);
    while(getline(f,txt)){
        if(txt=="Company Name: "+s){
            cout<<"application found !";
        }
    }
    f.clear();
    f.seekp(0,ios::end);
    
}

void del(){
    string s;
     string lines[7];
    bool found=false;
    f.close();
    ifstream fin("internship_applications");
    ofstream fout("temp.txt");
    cout<<"Enter company name to delete: ";
    cin>>s;
    while(getline(fin,lines[0])){
        for(int i=1;i<7;i++){
            getline(fin,lines[i]);
        }

        if(lines[2]=="Company Name: "+s){
            found=true;
        }
        else{
            for(int i=0;i<7;i++){
                fout<<lines[i]<<endl;
            }
        }
    }
    fin.close();
    fout.close();
    if(found){
        remove("internship_applications");
        rename("temp.txt","internship_applications");
        cout<<"Application deleted!"<<endl;
    }
    else{
        remove("temp.txt");
        cout<<"Application not found!"<<endl;
    }
    f.open("internship_applications",ios::in|ios::out|ios::app);
}

int main(){
    int key;
    if(f.is_open()){
    do{
        key=input();
        switch(key){
        case 1: add();
        break;

        case 2: view();
        break;

        case 3: search();
        break;

        case 4: del();
        break;
    }
    }while(key!=5);
}
    return 0;
}
