#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

string random_email(int id){
    int randomNumber = (rand() % 9000) + 1000;  //4 digit random number
    return "student_"+to_string(randomNumber)+"@iitd.ac.in";
}
string random_name(int id){
    return "name_"+to_string(id)+"@iitd.ac.in";
}

class HashTable {
private:
    static const int hashsize = 199; // Table size
    int delete_count = 0;
    int index_used = 0 ;
    pair<string, string> hashmap[hashsize];

    int converter(string email) {
        int sum = 0;
        for (char c : email) {
            if (c == '@') break;
            sum += (int)c;
        }
        return sum % hashsize;
    }

    void rehash() {
        pair<string, string> dup_hashmap[hashsize];
        for (int i = 0; i < hashsize; i++) {
            dup_hashmap[i] = hashmap[i];
            hashmap[i] = make_pair("", "");
        }
        delete_count = 0;
        for (int i = 0; i < hashsize; i++) {
            if (dup_hashmap[i].first != "" && dup_hashmap[i].first != "deleted_entry") {
                add(dup_hashmap[i].first, dup_hashmap[i].second);
            }
        }
    }

public:
    void choice_template() {
        cout << "\n Press any of the numerics : \n Exit --> 0 \n Insert Data --> 1 \n Find Detail --> 2 \n DeleteEmail --> 3 \n";
    }

    int Quad_prob(pair<string, string> details, int index) {
        for (int i = 0; i < hashsize; i++) {
            int new_index = (index + i * i) % hashsize;
            if (hashmap[new_index].first == "" || hashmap[new_index].first == "deleted_entry") {
                hashmap[new_index] = details;
                index_used++;
                return i; // i represents the number of probes (collisions)
            }
        }
        return -1; // Table is full
    }

    int find_index(string email) {
        int start_index = converter(email);
        for (int i = 0; i < hashsize; i++) {
            int exp_index = (start_index + i * i) % hashsize;
            if (hashmap[exp_index].first == "") return -1; // Empty slot → not found
            if (hashmap[exp_index].first == email) return exp_index;
        }
        return -1; // Not found after full scan
    }

    pair<string, string> find(string email) {
        int index = find_index(email);
        if (index == -1) return make_pair("", "");
        return hashmap[index];
    }

    int add(string email, string name) {
        if (find_index(email) != -1) {
            cout << "\nDuplicate entries not allowed\n";
            return -1;
        }
        int index = converter(email);
        int result = Quad_prob(make_pair(email, name), index);
        if (result == -1) {
            if(index_used == hashsize) cout << "Hash Table  Full. Cannot insert.\n";
            else cout<<"Can't insert secondary clusstering happened"<<endl;
        }
        return result;
    }

    bool Entry_delete(string email) {
        int exp_index = find_index(email);
        if (exp_index == -1) return false;
        hashmap[exp_index].first = "deleted_entry";
        hashmap[exp_index].second = "";
        index_used-=1;
        delete_count++;
        if (delete_count > hashsize / 2) {
            rehash();
        }
        return true;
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
            int coln = students_data.add(email,name);
            if(coln != -1)cout<<"Insertion successful , the no. of collisions are : "<<coln<<endl ;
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
    // for comparison
    // int total_coln = 0 ;
    // int successfull_insertions = 0;
    // for( int i=0 ; i<150 ; i++){
    //     string email = random_email(i);
    //     string name = random_name(i);
    //     int coln = students_data.add(email,name);
    //     if(coln != -1){
    //         cout<<"Succesfully inserted with collisions : "<<coln<<endl ;
    //         total_coln+=coln;
    //         successfull_insertions++;
    //     }
    // }
    // cout<<"\ntotal number of collisions are : "<<total_coln<<endl ;
    // cout<<"No. of successful insertions : "<<successfull_insertions<<endl;
}