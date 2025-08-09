#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <cstdlib>

using namespace std ;

string random_email(int id){
    int randomNumber = (rand() % 9000) + 1000;  //4 digit random number
    return "student_"+to_string(randomNumber)+"@iitd.ac.in";
}
string random_name(int id){
    return "name_"+to_string(id)+"@iitd.ac.in";
}


class HashTable{
    
    static const int hashsize = 199 ;
    vector<list<pair<string,string>>>hashmap;

    private:
    int converter(string email){
        int sum = 0;
        for (char c : email) {
            if (c == '@') break;
            sum += (int)c;
        }
        return sum % hashsize;
    }


    public:
    HashTable(){
        hashmap.resize(hashsize);
    }

    void choice_template() {
        cout << "\n Press any of the numerics : \n Exit --> 0 \n Insert Data --> 1 \n Find Detail --> 2 \n DeleteEmail --> 3 \n";
    }

    auto index_in_list(string element , int index){
        for(auto it = hashmap[index].begin() ; it != hashmap[index].end() ;it++ ){
            if(it->first == element){
                return it ;
            }
        }
        return hashmap[index].end();
    }

    int find_index(string email){
        int index = converter(email);
        //but we need to make sure if it is in the list or not (to handle duplicates or deletions)
        if(index_in_list(email,index) != hashmap[index].end()){
            return index ;
        }
        return -1 ; //not found 
    }

    pair<string,string> find(string email){
        int index = converter(email);
        auto it = index_in_list(email,index);
        if(it != hashmap[index].end()){
            return *it ; //we are using the iterator and we need to pass the pair found
        }
        return make_pair("","");
    }

    int add(string email , string name){
        int index = converter(email);
        if(index_in_list(email,index) != hashmap[index].end()){
            cout<<"\nDuplicates are not allowed\n";
            return -1 ;
        }
        hashmap[index].push_back(make_pair(email,name));
        return hashmap[index].size() ; 
    }

    bool Entry_delete(string email){
        int index = converter(email);
        auto it = index_in_list(email,index);
        //deletion in the list 
        if(it != hashmap[index].end()){
            hashmap[index].erase(it);
            return true;
        }
        return false ;
    }

    pair<int,int> avg_chain_length(){
        int occupied_index = 0;
        int total_length = 0;
        for(int i=0; i<hashsize ; i++){
            if(hashmap[i].size()>0){
                occupied_index++;
                total_length+=hashmap[i].size();
            }
        }
        return make_pair(occupied_index,(total_length)/occupied_index );
    }

};


int main(){
    HashTable students_data;
    cout<<"\n\nWelcome to the student's data management portal\n";
    cout<<"\nThe list of choices are : \n";
    

    while(true){
        students_data.choice_template();
        int choice ;
        cin >> choice ;
        if(choice == 0){
            cout<<"\n\n_____________Exiting the interface_____________\n\n";
            break;
        }
        else if(choice == 1){
            cout<<"Please enter email \n";
            string email , name;
            cin>>email ;
            cout<<"Please enter name \n";
            cin>>name ;
            int chain_length = students_data.add(email,name);
            if(chain_length != -1){
                cout<<"Inserted successfuly , the chain length is now : "<<chain_length<<endl ;
            }
        }else if(choice == 2){
            cout<<"\n Enter the email of the student you want to know the name of \n";
            string email ;
            cin>>email ;
            pair<string,string> result = students_data.find(email);
            if(result.first == ""){
                cout<<"\nNo such student\n";
                continue;
            }
            cout << "\nThe name corresponding to the email is : "<< result.second<<endl;
        }else if(choice == 3){
            cout<<"\nEnter the email of the student whose record is to be deleted \n";
            string email ;
            cin>>email ;
            bool isdeleted = students_data.Entry_delete(email);
            if(isdeleted){
                cout<<"\nRecord deleted Successfully\n";
                continue;
            }
            cout<<"\nNo such record exists\n";
        }else{
            cout<<"\nPlease enter a valid input \n";
        }
    }

    // int total_len = 0 ;
    // int coln_count = 0 ;
    // for(int i=0 ; i<150;i++){
    //     string email = random_email(i);
    //     string name = random_name(i);
    //     int list_len=students_data.add(email,name);
    //     if(list_len!=-1){
    //         cout<<"successfully added , the list length at particular index is now: "<<list_len<<endl;
    //         coln_count += list_len ;
    //     }
    // }

    // //for evaluation we would need to find the average chain length
    // cout<<"the total collision count : "<<coln_count<<endl;
    // cout<<"the total indices of lists utilised is : "<<students_data.avg_chain_length().first<<endl;
    // cout<<"the avg chain length is : "<<students_data.avg_chain_length().second<<endl;
}