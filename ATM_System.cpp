#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

/*
🏦 ATM System (C++)
A console-based banking system using file storage.

🔹 Features:
1️- Login with Account Number & PIN
2️- Withdraw (Quick / Normal) 💸
3️- Deposit & Check Balance 💰
4️- Data saved in Clients.txt 📂

*/

using namespace std;

struct sClient {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

enum enMainMenueOption {
    eQuickWithdraw = 1, eNormalWithdraw = 2,
    eDeposit = 3, eCheckBalance = 4, eExit = 5
};

const string ClientsFileName = "Clients.txt";

sClient CurrentClient;

void ShowMainMenue();
void Login();
void ShowQuickWithdrawScreen();
void ShowNormalWithdrawScreen();
void ShowDepositScreen();

vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord;


    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, pos + Delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1);
    }

    return vString;

}


sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
    sClient Client;
    vector<string> vClientData;
    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]); //cast string to double
    return Client;
}


string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{

    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
}


vector <sClient> LoadCleintsDataFromFile(string FileName)
{
    vector <sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode

    if (MyFile.is_open())
    {
        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return vClients;
}



bool FindClientByAccountNumberAndPinCode(string AccountNumber, string PinCode, sClient& Client) {

    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    for (sClient& C : vClients) {

        if (C.AccountNumber == AccountNumber && C.PinCode == PinCode) {

            Client = C;
            return true;
        }

    }

    return false;

}



vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite

    string DataLine;

    if (MyFile.is_open())
    {
        for (sClient C : vClients)
        {
            DataLine = ConvertRecordToLine(C);
            MyFile << DataLine << endl;
        }

        MyFile.close();
    }

    return vClients;
}


bool DepositBalanceToClientByAccountNumber(string AccountNumber , double Amount , vector <sClient> &vClients ) {

    char Answer = 'n';

    cout << "\n\nAre you sure you want to perfrom this transaction ? y/n? \n";
    cin >> Answer;

    if (Answer == 'Y' || Answer == 'y') {


       for (sClient& C : vClients) {

            if (C.AccountNumber == AccountNumber) {

                C.AccountBalance += Amount;

                SaveCleintsDataToFile(ClientsFileName, vClients);

                cout << "\n\nDone Sucessfully . New balance : " << C.AccountBalance << "\n\n";

                return true;

            }

       }


        return false;

    }



}



short ReadQuickWithdrawOption() {
    
    short Choice = 0;

    while (Choice < 1 || Choice > 9) {

        cout << "\n\nChoose what to do from [1] to [9] ? ";
        cin>> Choice;

    }

    return Choice;
}


short GetQuickWithDrawAmount(short QuickWithDrawOption) {
    
    switch (QuickWithDrawOption) {

        case 1 : 
          return 20;
        
        case 2:
            return 50;

        case 3 : 
          return 100;
        
        case 4 : 
          return 200;

        case 5 : 
          return 400;

       case 6:
          return 600;

       case 7 : 
         return 800;

       case 8 :
         return 1000;
       
       default :
         return 0;
       
    }
}


void PerfromQuickWithdrawOption(short QuickWithDrawOption) {

     if(QuickWithDrawOption == 9)
        return;

     short WithDrawBalance = GetQuickWithDrawAmount(QuickWithDrawOption);

     if (WithDrawBalance > CurrentClient.AccountBalance) {

         cout << "\nThe amount exceeds your balance, make another choice.\n";
         cout << "Press any key to continue... ";
         system("pause>0");

         ShowQuickWithdrawScreen();

         return;
     }

     vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
     DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber , WithDrawBalance * -1 , vClients );
     CurrentClient.AccountBalance -= WithDrawBalance;

}


double ReadDepositAmount() {

    double amount = 0;
    cout << "\nEnter Positive Deposit Amount ? ";

    cin >> amount;
    while (amount <= 0) 
    {
        cout << "\nEnter Positive Deposit Amount ? ";
        cin >> amount;
    }

    return amount;

}


void PerformDepositOption() {

    double DepositAmount = ReadDepositAmount();

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, DepositAmount , vClients);
    CurrentClient.AccountBalance += DepositAmount;


}


void ShowDepositScreen() {

    system("cls");
    cout << "===========================================\n";
    cout << "\t\tDeposit Screen\n";
    cout << "===========================================\n";

    PerformDepositOption();

}

void ShowCheckBalanceScreen() {

    system("cls");
    cout << "===========================================\n";
    cout << "\t\tCheck Balance Screen\n";
    cout << "===========================================\n";

    cout << "Your Balance is : " << CurrentClient.AccountBalance ;
}


int ReadWithDrawAmount() {

    int amount = 0;
    cout << "\n\nEnter an amount multiple of 5's ? ";

    cin >> amount;
    while (amount % 5 != 0)
    {
        cout << "\nEnter an amount multiple of 5's ? ";
        cin >> amount;
    }

    return amount;

}


void PerfromNormalWithdrawOption() {

    int WithDrawBalance = ReadWithDrawAmount();

    if (WithDrawBalance > CurrentClient.AccountBalance) {

        cout << "\nThe amount exceeds your balance, make another choice.\n";
        cout << "Press any key to continue... ";
        system("pause>0");

        ShowNormalWithdrawScreen();

        return;
    }

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithDrawBalance * -1, vClients);
    CurrentClient.AccountBalance -= WithDrawBalance;

}


void ShowNormalWithdrawScreen() {

    system("cls");
    cout << "===========================================\n";
    cout << "\t\tQuick Withdraw Screen\n";
    cout << "===========================================\n";

    cout << "\nYour Balance is " << CurrentClient.AccountBalance;

    PerfromNormalWithdrawOption();

}


void ShowQuickWithdrawScreen() {

    system("cls");
    cout << "===========================================\n";
    cout << "\t\tQuick Withdraw Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] 20\t\t [2] 50\n";
    cout << "\t[3] 100\t\t [4] 200\n";
    cout << "\t[5] 400\t\t [6] 600\n";
    cout << "\t[7] 800\t\t [8] 1000\n";
    cout << "\t[9] Exit\n";
    cout << "===========================================\n";
    cout << "Your Balance is " << CurrentClient.AccountBalance;

    PerfromQuickWithdrawOption(ReadQuickWithdrawOption());

}


void GoBackToMainMenue() {

    cout << "\n\nPress any key to go back to Main Menue...";

    system("pause>0");

    ShowMainMenue();

}


short ReadMainMenueOption() {

    short choice = 0;

    cout << "\nchoose what do you want to do ? [1 to 5]? ";
    cin >> choice;

    return choice;

}



void PerfromATMMainMenueOperation(enMainMenueOption MainMenueOption) {

    switch (MainMenueOption) {

    case enMainMenueOption::eQuickWithdraw:
        ShowQuickWithdrawScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOption::eNormalWithdraw:
        ShowNormalWithdrawScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOption::eDeposit:
        ShowDepositScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOption::eCheckBalance:
        ShowCheckBalanceScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOption::eExit:
        Login();
        break;

    }

}


void ShowMainMenue() {

    system("cls");
    cout << "===========================================\n";
    cout << "\t\tATM Main Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "===========================================\n";

    PerfromATMMainMenueOperation((enMainMenueOption)ReadMainMenueOption());
}


bool LoadClientInfo(string AccountNumber, string PinCode) {

    if (FindClientByAccountNumberAndPinCode(AccountNumber, PinCode, CurrentClient)) {
        return true;
    }
    else {
        return false;
    }

}


void Login() {

    bool LoginFailed = false;
    string AccountNumber, PinCode;

    do {
        system("cls");
        cout << "\n-----------------------------------\n";
        cout << "\tLogin Screen";
        cout << "\n-----------------------------------\n";

        if (LoginFailed) {
            cout << "\nInvalid Account Number / Pin Code!\n";
        }


        cout << "\nEnter Account Number? ";
        cin >> AccountNumber;



        cout << "\nEnter Pin Code? ";
        cin >> PinCode;

        LoginFailed = !LoadClientInfo(AccountNumber, PinCode);


    } while (LoginFailed);

    ShowMainMenue();

}


int main()
{
    Login();
}


