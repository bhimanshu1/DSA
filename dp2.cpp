#include<bits/stdc++.h>
#include<iostream>
using namespace std;

class BankAccount {
    private:
        int balance;

    // this balance is private

    public:

        void setBalance(int amount){
            if (amount >= 0){
                balance = amount;
            }
        }

        int getBalance(int amount){
            return balance;
        }

        void deposite(int amount){
            if (amount > 0){
                balance += amount;
                return;
            }
            cout << "Enter a Valid Amount" << endl;
            return;
        }
}