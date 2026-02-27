#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<cstdlib>

using namespace std;

char score2grade(int score){
    if(score >= 80) return 'A';
    if(score >= 70) return 'B';
    if(score >= 60) return 'C';
    if(score >= 50) return 'D';
    else return 'F';
}

string toUpperStr(string x){
    string y = x;
    for(unsigned i = 0; i < x.size();i++) y[i] = toupper(x[i]);
    return y;
}

void importDataFromFile(string filename,vector<string> &names,vector<int> &scores,vector<char> &grades){
    ifstream files(filename);
    string s;
    while(getline(files,s)){
        const char*sentence=s.c_str();
        char format[] = "%[^:]: %d %d %d";
        char name[100];
        int a,b,c;
        sscanf(sentence,format,name,&a,&b,&c);
        names.push_back(name);
        int sumsc=a+b+c;
        scores.push_back(sumsc);
        char grade=score2grade(sumsc);
        grades.push_back(grade);
        
    }
    
}
void getCommand(string &command, string &key){
    cout << "Please input your command:" <<"\n";
    string s;
    getline(cin,s);
    int start=0;
    int end1=s.find(" ");
    command=s.substr(start,end1-start);
    key=s.substr(end1+1);
    
    
    

}
void searchName(vector<string> names, vector<int> scores, vector<char> grades,string key){
    int index=-1;
    
    for(unsigned int i=0;i<names.size();i++){
        if(toUpperStr(names[i])==key){
            index=i;
            
            break;
        }
    }
    cout << "---------------------------------" <<endl ;
    if(index!=-1){
        cout << names[index] <<"'s score = " << scores[index] << endl;
        cout << names[index] <<"'s grade = " << grades[index] << endl;
        
    }else{
        cout <<"Cannot found."<<endl;
    }
    cout << "---------------------------------"<<"\n";


}
void searchGrade(vector<string> &names, vector<int> &scores, vector<char> &grades, string key){
    int index=-1;
    cout << "---------------------------------" <<endl ;
    for(unsigned int i=0;i<names.size();i++){
        if(grades[i]==key[0]){
            cout<< names[i] << " (" << scores[i] <<")" <<endl;
            index=1;
        }
    }
    if(index==-1){cout << "Cannot found." <<endl;}
    cout << "---------------------------------"<<endl;
   
    


}


int main(){
    string filename = "name_score.txt";
    vector<string> names;
    vector<int> scores;
    vector<char> grades; 
    importDataFromFile(filename, names, scores, grades);
    
    do{
        string command, k,key;
        getCommand(command,key);
        command = toUpperStr(command);
        key = toUpperStr(key);
        if(command == "EXIT") break;
        else if(command == "GRADE") searchGrade(names, scores, grades, key);
        else if(command == "NAME") searchName(names, scores, grades, key);
        else{
            cout << "---------------------------------\n";
            cout << "Invalid command.\n";
            cout << "---------------------------------\n";
        }
    }while(true);
    
    return 0;
}