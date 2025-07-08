

import java.io.*;
import java.util.*;

class InsufficientFundsException extends Exception {}
class InsufficientDepositException extends Exception {}

class Account implements Serializable {
    private static final long serialVersionUID = 1L;
    private static final float MIN_BALANCE = 500f;
    private static long nextAccountNumber = 0;

    private long accountNumber;
    private String firstName;
    private String lastName;
    private float balance;

    public Account() {}

    public Account(String fname, String lname, float balance) {
        nextAccountNumber++;
        this.accountNumber = nextAccountNumber;
        this.firstName = fname;
        this.lastName = lname;
        this.balance = balance;
    }

    public long getAccNo() { return accountNumber; }
    public String getFirstName() { return firstName; }
    public String getLastName() { return lastName; }
    public float getBalance() { return balance; }

    public void deposit(float amount) throws InsufficientDepositException {
       
        balance += amount;
    }

    public void withdraw(float amount) throws InsufficientFundsException {
        if (balance - amount < MIN_BALANCE)
            throw new InsufficientFundsException();
        balance -= amount;
    }

    public static void setLastAccountNumber(long accNo) {
        nextAccountNumber = accNo;
    }

    public static long getLastAccountNumber() {
        return nextAccountNumber;
    }

    public String toString() {
        return "First Name: " + firstName + "\n" +
               "Last Name: " + lastName + "\n" +
               "Account Number: " + accountNumber + "\n" +
               "Balance: " + balance + "\n";
    }
}

class Bank {
    private Map<Long, Account> accounts = new HashMap<>();
    private static final String FILE_NAME = "Bank.ser";

    public Bank() {
        try (ObjectInputStream ois = new ObjectInputStream(new FileInputStream(FILE_NAME))) {
            while (true) {
                Account account = (Account) ois.readObject();
                accounts.put(account.getAccNo(), account);
                Account.setLastAccountNumber(account.getAccNo());
            }
        } catch (EOFException e) {
            // End of file reached
        } catch (Exception e) {
            // File might not exist yet
        }
    }

    public Account openAccount(String fname, String lname, float balance) {
        if (balance < 500) {
            System.out.println("Error: Initial deposit must be at least 500");
            return null;
        }
        Account account = new Account(fname, lname, balance);
        accounts.put(account.getAccNo(), account);
        saveToFile();
        return account;
    }

    public Account balanceEnquiry(long accNo) {
        return accounts.get(accNo);
    }

    public Account deposit(long accNo, float amount) throws InsufficientDepositException {
        Account acc = accounts.get(accNo);
        acc.deposit(amount);
        saveToFile();
        return acc;
    }

    public Account withdraw(long accNo, float amount) throws InsufficientFundsException {
        Account acc = accounts.get(accNo);
        acc.withdraw(amount);
        saveToFile();
        return acc;
    }

    public void closeAccount(long accNo) {
        accounts.remove(accNo);
        saveToFile();
    }

    public void showAllAccounts() {
        for (Account acc : accounts.values()) {
            System.out.println(acc);
        }
    }

    private void saveToFile() {
        try (ObjectOutputStream oos = new ObjectOutputStream(new FileOutputStream(FILE_NAME))) {
            for (Account acc : accounts.values()) {
                oos.writeObject(acc);
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
}

public class BankingSystem {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        Bank bank = new Bank();
        int choice;

        do {
            System.out.println("\n***Banking System***");
            System.out.println("1. Open Account");
            System.out.println("2. Balance Enquiry");
            System.out.println("3. Deposit");
            System.out.println("4. Withdraw");
            System.out.println("5. Close Account");
            System.out.println("6. Show All Accounts");
            System.out.println("7. Exit");
            System.out.print("Enter your choice: ");
            choice = sc.nextInt();

            switch (choice) {
                case 1:
                    System.out.print("Enter First Name: ");
                    String fname = sc.next();
                    System.out.print("Enter Last Name: ");
                    String lname = sc.next();
                    System.out.print("Enter Initial Balance: ");
                    float bal = sc.nextFloat();
                    Account newAcc = bank.openAccount(fname, lname, bal);
                    if (newAcc != null) {
                        System.out.println("Account Created:" + newAcc);
                    }
                    break;
                case 2:
                    System.out.print("Enter Account Number: ");
                    long accNo = sc.nextLong();
                    System.out.println("\nAccount Details:\n" + bank.balanceEnquiry(accNo));
                    break;
                case 3:
                    System.out.print("Enter Account Number: ");
                    accNo = sc.nextLong();
                    System.out.print("Enter Amount: ");
                    float dep = sc.nextFloat();
                    try {
                        System.out.println("\nDeposited:\n" + bank.deposit(accNo, dep));
                    } catch (InsufficientDepositException e) {
                        System.out.println("\nError: Amount must be at least 500");
                    }
                    break;
                case 4:
                    System.out.print("Enter Account Number: ");
                    accNo = sc.nextLong();
                    System.out.print("Enter Amount: ");
                    float wd = sc.nextFloat();
                    try {
                        System.out.println("\nWithdrawn:\n" + bank.withdraw(accNo, wd));
                    } catch (InsufficientFundsException e) {
                        System.out.println("\nError: Insufficient funds");
                    }
                    break;
                case 5:
                    System.out.print("Enter Account Number: ");
                    accNo = sc.nextLong();
                    bank.closeAccount(accNo);
                    System.out.println("Account closed.");
                    break;
                case 6:
                    bank.showAllAccounts();
                    break;
                case 7:
                    System.out.println("Exiting...");
                    break;
                default:
                    System.out.println("Invalid choice.");
            }
        } while (choice != 7);

        sc.close();
    }
}





































#include<iostream>
#include<fstream>
#include<cstdlib>
#include<vector>
#include<map>
using namespace std;
#define MIN_BALANCE 500
class InsufficientFunds{};
class Account
{
private:
 long accountNumber;
 string firstName;
 string lastName;
 float balance;
 static long NextAccountNumber;
public:
 Account(){}
 Account(string fname,string lname,float balance);
 long getAccNo(){return accountNumber;}
 string getFirstName(){return firstName;}
 string getLastName(){return lastName;}
 float getBalance(){return balance;}

 void Deposit(float amount);
 void Withdraw(float amount);
 static void setLastAccountNumber(long accountNumber);
 static long getLastAccountNumber();
 friend ofstream & operator<<(ofstream &ofs,Account &acc);
 friend ifstream & operator>>(ifstream &ifs,Account &acc);
 friend ostream & operator<<(ostream &os,Account &acc);
};
long Account::NextAccountNumber=0;
class Bank
{
private:
 map<long,Account> accounts;
public:
 Bank();
 Account OpenAccount(string fname,string lname,float balance);
 Account BalanceEnquiry(long accountNumber);
 Account Deposit(long accountNumber,float amount);
 Account Withdraw(long accountNumber,float amount);
 void CloseAccount(long accountNumber);
 void ShowAllAccounts();
 ~Bank();
};
int main()
{
 Bank b;
 Account acc;

 int choice;
 string fname,lname;
 long accountNumber;
 float balance;
 float amount;
 cout<<"***Banking System***"<<endl;
 do
 {
 cout<<"\n\tSelect one option below ";
 cout<<"\n\t1 Open an Account";
 cout<<"\n\t2 Balance Enquiry";
 cout<<"\n\t3 Deposit";
 cout<<"\n\t4 Withdrawal";
 cout<<"\n\t5 Close an Account";
 cout<<"\n\t6 Show All Accounts";
 cout<<"\n\t7 Quit";
 cout<<"\nEnter your choice: ";
 cin>>choice;
 switch(choice)
 {
 case 1:
 cout<<"Enter First Name: ";
cin>>fname;
cout<<"Enter Last Name: ";
cin>>lname;
cout<<"Enter initil Balance: ";
cin>>balance;
 acc=b.OpenAccount(fname,lname,balance);
 cout<<endl<<"Congradulation Account is Created"<<endl;
 cout<<acc;
break;
 case 2:
 cout<<"Enter Account Number:";
cin>>accountNumber;
 acc=b.BalanceEnquiry(accountNumber);
 cout<<endl<<"Your Account Details"<<endl;
 cout<<acc;
break;
 case 3:
 cout<<"Enter Account Number:";
cin>>accountNumber;
cout<<"Enter Balance:";
cin>>amount;
 acc=b.Deposit(accountNumber, amount);
 cout<<endl<<"Amount is Deposited"<<endl;
 cout<<acc;
break;
 case 4:
 cout<<"Enter Account Number:";
cin>>accountNumber;
cout<<"Enter Balance:";
cin>>amount;
 acc=b.Withdraw(accountNumber, amount);
 cout<<endl<<"Amount Withdrawn"<<endl;
 cout<<acc;
break;
 case 5:
 cout<<"Enter Account Number:";
cin>>accountNumber;
 b.CloseAccount(accountNumber);
 cout<<endl<<"Account is Closed"<<endl;
 cout<<acc;
 case 6:
 b.ShowAllAccounts();
 break;
 case 7: break;
 default:
 cout<<"\nEnter corret choice";
exit(0);
 }
 }while(choice!=7);

 return 0;
}
Account::Account(string fname,string lname,float balance)
{
 NextAccountNumber++;
 accountNumber=NextAccountNumber;
 firstName=fname;
 lastName=lname;
 this->balance=balance;
}
void Account::Deposit(float amount)
{
 balance+=amount;
}
void Account::Withdraw(float amount)
{
 if(balance-amount<MIN_BALANCE)
 throw InsufficientFunds();
 balance-=amount;
}
void Account::setLastAccountNumber(long accountNumber)
{
 NextAccountNumber=accountNumber;
}
long Account::getLastAccountNumber()
{
 return NextAccountNumber;
}
ofstream & operator<<(ofstream &ofs,Account &acc)
{
 ofs<<acc.accountNumber<<endl;
 ofs<<acc.firstName<<endl;
 ofs<<acc.lastName<<endl;
 ofs<<acc.balance<<endl;
 return ofs;
}
ifstream & operator>>(ifstream &ifs,Account &acc)
{
 ifs>>acc.accountNumber;
 ifs>>acc.firstName;
 ifs>>acc.lastName;
 ifs>>acc.balance;
 return ifs;

}
ostream & operator<<(ostream &os,Account &acc)
{
 os<<"First Name:"<<acc.getFirstName()<<endl;
 os<<"Last Name:"<<acc.getLastName()<<endl;
 os<<"Account Number:"<<acc.getAccNo()<<endl;
 os<<"Balance:"<<acc.getBalance()<<endl;
 return os;
}
Bank::Bank()
{

 Account account;
 ifstream infile;
 infile.open("Bank.data");
 if(!infile)
 {
 //cout<<"Error in Opening! File Not Found!!"<<endl;
 return;
 }
 while(!infile.eof())
 {
 infile>>account;
 accounts.insert(pair<long,Account>(account.getAccNo(),account));
 }
 Account::setLastAccountNumber(account.getAccNo());

 infile.close();

}
Account Bank::OpenAccount(string fname,string lname,float balance)
{
 ofstream outfile;
 Account account(fname,lname,balance);
 accounts.insert(pair<long,Account>(account.getAccNo(),account));

 outfile.open("Bank.data", ios::trunc);

 map<long,Account>::iterator itr;
 for(itr=accounts.begin();itr!=accounts.end();itr++)
 {
 outfile<<itr->second;
 }
 outfile.close();
 return account;
}
Account Bank::BalanceEnquiry(long accountNumber)
{
 map<long,Account>::iterator itr=accounts.find(accountNumber);
 return itr->second;
}
Account Bank::Deposit(long accountNumber,float amount)
{
 map<long,Account>::iterator itr=accounts.find(accountNumber);
 itr->second.Deposit(amount);
 return itr->second;
}
Account Bank::Withdraw(long accountNumber,float amount)
{
 map<long,Account>::iterator itr=accounts.find(accountNumber);
 itr->second.Withdraw(amount);
 return itr->second;
}
void Bank::CloseAccount(long accountNumber)
{
 map<long,Account>::iterator itr=accounts.find(accountNumber);
 cout<<"Account Deleted"<<itr->second;
 accounts.erase(accountNumber);
}

void Bank::ShowAllAccounts()
{
 map<long,Account>::iterator itr;
 for(itr=accounts.begin();itr!=accounts.end();itr++)
 {
 cout<<"Account "<<itr->first<<endl<<itr->second<<endl;
 }
}
Bank::~Bank()
{
 ofstream outfile;
 outfile.open("Bank.data", ios::trunc);

 map<long,Account>::iterator itr;
 for(itr=accounts.begin();itr!=accounts.end();itr++)
 {
 outfile<<itr->second;
 }
 outfile.close();
}
