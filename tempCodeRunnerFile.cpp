#include<bits/stdc++.h>
using namespace std;
class BankAccount{
    int balance;
    mutex mtx;
    condition_variable cv;
    public:
    BankAccount(int b):balance(b){}
    void deposit(int amount){
        lock_guard<mutex>lock(mtx);
        if(amount<=0){
            throw invalid_argument("****invalid deposit****");
        }
        balance+=amount;
        cout<<" amount deposited : "<<amount<<" , avalible balance : "<<balance<<"\n";
        cv.notify_all();
    }
    void withdraw(int amount){
        unique_lock<mutex>lock(mtx);
        cv.wait(lock,[&](){
            return balance>=amount;
        });
        balance -=amount;
        cout<<"withdrawal amount: "<<amount<<" , avaliable balance : "<<balance<<"\n";
    }
    void checkbalance(){
        lock_guard<mutex>lock(mtx);
        cout<<" avaliable balance: "<<balance<<"\n";
    }
};
void handleRequest(int choice,int amount,BankAccount &acc){
    try{
        if(choice==1){
            acc.deposit(amount);
        }else if(choice==2){
            acc.withdraw(amount);
        }else{
            acc.checkbalance();
        }
    }catch(const exception &e){
        cout<<"error: "<<e.what()<<"\n";
    }
}
int main(){
    BankAccount acc(10000);
    int n;
    cout<<"enter number of requests : ";
    cin>>n;
    vector<thread>threads;
    vector<pair<int,int>>request;
    for(int i=0;i<n;i++){
        int choice,amount=0;
        cout<<"choice 1 : deposit \nchoice 2 : withdraw\nchoice 3 : checkbalance\n";
        cout<<"enter choice : ";
        cin>>choice;
        if(choice==1||choice==2){
            cout<<"enter amount : ";
            cin>>amount;
        }
        request.push_back({choice,amount});
        for(auto &req : request)
        threads.emplace_back(handleRequest,req.first,req.second,ref(acc));
    }
    for(auto & t:threads){
        t.join();
    }
    cout<<"final balance check: \n";
    acc.checkbalance();
    return 0;
}
