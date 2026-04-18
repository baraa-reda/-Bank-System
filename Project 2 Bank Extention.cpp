#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;

const string ClientsFileName = "Clients.txt";

enum enMenue { eShowClientList = 1, eAddNewClient, eDeleteClient, eUpdateClient, eFindClient,eTransations, eExit };

enum enTransatcions { eDeposit = 1, eWithdraw, eTotalBalances, eMainMenue };

void ShowMainMenue();

void ShowTransactionsMenue();

struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0;
    bool MarkForDelete = false;
};

vector <string> SplitString(string S1, string delim)
{
    vector < string > vString;
    short pos = 0;
    string sWord;

    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);

        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, pos + delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1);
    }

    return vString;
}

stClient ConvertLineToRecord(string S1, string seperator = "#//#")
{
    vector <string> vString = SplitString(S1, seperator);
    stClient Client;

    Client.AccountNumber = vString[0];
    Client.PinCode = vString[1];
    Client.Name = vString[2];
    Client.Phone = vString[3];
    Client.AccountBalance = stod(vString[4]);

    return Client;
}

string ConvertRecordToLine(stClient Client, string Seperator = "#//#")
{
    string S1;

    S1 += Client.AccountNumber + Seperator;
    S1 += Client.PinCode + Seperator;
    S1 += Client.Name + Seperator;
    S1 += Client.Phone + Seperator;
    S1 += to_string(Client.AccountBalance);

    return S1;
}

string ReadAccountNumber()
{
    string AccountNumber;
    cout << "Please Enter Account Number ? ";
    cin >> AccountNumber;
    return AccountNumber;
}

vector <stClient> LoadClientsDataFromFile(string FileName)
{
    vector <stClient> vClients;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        stClient Client;
        string Line;

        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            vClients.push_back(Client);
        }

        MyFile.close();
    }

    return vClients;
}

bool FindClientByAccountNumber(vector <stClient>& vClients, stClient& Client, string AccountNumber)
{
    for (stClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }

    return false;
}

bool ClientExistByAccountNumber(string AccountNumber, string FileName)
{
    vector <stClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        stClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
            vClients.push_back(Client);
        }

        MyFile.close();
        return false;
    }

    return false;
}

stClient ReadClientInfo()
{
    stClient C;

    cout << "\n\nEnter Account Number ? ";
    getline(cin >> ws, C.AccountNumber);

    while (ClientExistByAccountNumber(C.AccountNumber, ClientsFileName))
    {
        cout << "\n\nClient with [" << C.AccountNumber << "] is already exist, "
            << "Enter another Account Number ? ";
        getline(cin >> ws, C.AccountNumber);
    }

    cout << "\nEnter Pin Code ? ";
    getline(cin, C.PinCode);
    cout << "\nEnter Name ? ";
    getline(cin, C.Name);
    cout << "\nEnter Phone Number ? ";
    getline(cin, C.Phone);
    cout << "\nEnter Account Balace ? ";
    cin >> C.AccountBalance;

    return C;
}

void ShowClientInfo(stClient C)
{
    cout << "\n\nThe following are client details : \n";
    cout << "-------------------------------------\n";
    cout << "\nAccount Number   : " << C.AccountNumber;
    cout << "\nPin Code         : " << C.PinCode;
    cout << "\nName             : " << C.Name;
    cout << "\nPhone            : " << C.Phone;
    cout << "\nAccount Balance  : " << C.AccountBalance << endl;
    cout << "-------------------------------------\n";
}

bool MarkClientForDelete(vector <stClient>& vClients, string AccountNumber)
{
    for (stClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }

    return false;
}

vector <stClient> SaveClientsDataToFile(string FileName, vector <stClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);

    if (MyFile.is_open())
    {
        string Line;

        for (stClient& Client : vClients)
        {
            if (Client.MarkForDelete == false)
            {
                Line = ConvertRecordToLine(Client);

                MyFile << Line << endl;
            }
        }

        MyFile.close();
    }

    return vClients;
}

void AddDataToFile(string FileName, string stDataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << stDataLine << endl;

        MyFile.close();
    }


}

void AddNewClient()
{
    stClient Client;
    Client = ReadClientInfo();
    AddDataToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddClients()
{
    char AddMore = 'n';

    do
    {
        AddNewClient();

        cout << "\n\nClient Added Successfully, do you want to add more client ? ( Y | N ) ? ";
        cin >> AddMore;

    } while (tolower(AddMore) == 'y');

}

void ShowAddNewClientsScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Add New Cleint Screen";
    cout << "\n---------------------------------------------\n";
    cout << "Adding New Client : \n";

    AddClients();
}

stClient ReadUpdatedClientInfo(string AccountNumber)
{
    stClient C;
    C.AccountNumber = AccountNumber;

    cout << "\nEnter Pin Code ? ";
    getline(cin >> ws, C.PinCode);
    cout << "\nEnter Name ? ";
    getline(cin, C.Name);
    cout << "\nEnter Phone Number ? ";
    getline(cin, C.Phone);
    cout << "\nEnter Account Balace ? ";
    cin >> C.AccountBalance;

    return C;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector <stClient>& vClients)
{
    stClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(vClients, Client, AccountNumber))
    {
        ShowClientInfo(Client);
        cout << "\nAre you sure you want to delete this account ? ( y | n ) ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            MarkClientForDelete(vClients, AccountNumber);
            SaveClientsDataToFile(ClientsFileName, vClients);

            vClients = LoadClientsDataFromFile(ClientsFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found ";
        return false;
    }
}

void ShowDeleteClientScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Delete Cleint Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <stClient>& vClients)
{
    stClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(vClients, Client, AccountNumber))
    {
        ShowClientInfo(Client);
        cout << "\nAre you sure you want to update this account ? ( y | n ) ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            for (stClient& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ReadUpdatedClientInfo(AccountNumber);
                    break;
                }
            }

            SaveClientsDataToFile(ClientsFileName, vClients);

            cout << "\n\nClient Updated Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found ";
        return false;
    }
}

void ShowUpdateClientScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Update Cleint Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}

void FindClient(string AccountNumber, vector <stClient> vClients)
{
    stClient C;

    if (FindClientByAccountNumber(vClients, C, AccountNumber))
    {
        ShowClientInfo(C);
    }
    else
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found ";
    }
}

void ShowFindClientScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Find Cleint Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    FindClient(AccountNumber, vClients);
}

bool Deposit(vector <stClient>& vClients, string AccountNumber)
{
    stClient Client;
    int DepositMount = 0;
    char Answer = 'Y';

    if (FindClientByAccountNumber(vClients, Client, AccountNumber))
    {
        ShowClientInfo(Client);

        cout << "\nPlease enter deposit amount : ";
        cin >> DepositMount;
        cout << "\n\nAre you sure you want to perform this Transaction ? ( y | n ) ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            for (stClient& c : vClients)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c.AccountBalance += DepositMount;
                    break;
                }
            }

            SaveClientsDataToFile(ClientsFileName, vClients);
            return true;
        }
 
    }
    else
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found ";
        return false;
    }
}

void ShowDepositScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Deposit Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    Deposit(vClients, AccountNumber);
}

bool Withdraw(vector<stClient>& vClients, string AccountNumber)
{
    stClient Client;
    int WithdrawAmount = 0;
    char Answer = 'Y';

    if (FindClientByAccountNumber(vClients, Client, AccountNumber))
    {
        ShowClientInfo(Client);

        cout << "\nPlease enter withdraw amount : ";
        cin >> WithdrawAmount;

        while (WithdrawAmount > Client.AccountBalance)
        {
            cout << "\n\nAmount Exceeds the balance, you can withdraw up to "
                << Client.AccountBalance;
            cout << "\nPlease enter another amount: ";
            cin >> WithdrawAmount;
        }

        cout << "\n\nAre you sure you want to perform this Transaction ? ( y | n ) ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            for (stClient& c : vClients)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c.AccountBalance -= WithdrawAmount;
                    break;
                }
            }

            SaveClientsDataToFile(ClientsFileName, vClients);
            return true;
        }
    }
    else
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found ";
    }

    return false;
}

void ShowWithdrawScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Withdraw Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    Withdraw(vClients, AccountNumber);
}

short ReadUserChoice()
{
    short Choice;
    cout << "\nChoose what do you want to do [1 to 7] ? ";
    cin >> Choice;
    return Choice;
}

short ReadTransactionChoice()
{
    short Choice;
    cout << "\nChoose what do you want to do [1 to 4] ? ";
    cin >> Choice;
    return Choice;
}

void PrintClientRecord(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintBalanceClientRecord(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void MainMenueScreen()
{
    cout << "\n=============================================\n";
    cout << setw(10) << "              Main Menue Screen   ";
    cout << "\n=============================================\n";

    cout << setw(6) << "[1] Show Client List. \n";
    cout << setw(6) << "[2] Add New Client. \n";
    cout << setw(6) << "[3] Delete Client. \n";
    cout << setw(6) << "[4] Update Client. \n";
    cout << setw(6) << "[5] Find Client. \n";
    cout << setw(6) << "[6] Transactions. \n";
    cout << setw(6) << "[7] Exit. \n";

    cout << "\n=============================================\n";
}

void TransactionsMenueScreen()
{
    cout << "\n=============================================\n";
    cout << setw(10) << "         Transactions Menue Screen   ";
    cout << "\n=============================================\n";

    cout << setw(6) << "[1] Deposit. \n";
    cout << setw(6) << "[2] Withdraw. \n";
    cout << setw(6) << "[3] Total Balances. \n";
    cout << setw(6) << "[4] Main Menue. \n";

    cout << "\n=============================================\n";
}

void PrintClientsDashBoard()
{
    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System! ";

    for (stClient& Client : vClients)
    {
        PrintClientRecord(Client);
        cout << endl;
    }

    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}

void PrintTotalBalancesDashBoard()
{
    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System! ";

    double TotalBalances = 0;

    for (stClient& Client : vClients)
    {
        PrintBalanceClientRecord(Client);
        TotalBalances += Client.AccountBalance;
        cout << endl;
    }

    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    cout << "\t\t\t\t Total Balances = " << TotalBalances << endl;
}

void GoBackToMainMenu()
{
    cout << "\n\nPress any key to return to main menu...";
    system("pause > nul");
    ShowMainMenue();
}

void GoBackToTransactionsScreen()
{
    cout << "\n\nPress any key to return to transaction menu...";
    system("pause > nul");
    ShowTransactionsMenue();
}

void ShowEndScreen()
{
    system("cls");
    cout << "\n------------------------------------\n";
    cout << "\tProgramm Ends :-) ";
    cout << "\n------------------------------------\n";
}

void PerformTransactionsOption(enTransatcions TransactionOption)
{
    switch (TransactionOption)
    {
    case enTransatcions::eDeposit:
    {
        ShowDepositScreen();
        GoBackToTransactionsScreen();
        break;
    }
    case enTransatcions::eWithdraw:
    {
        ShowWithdrawScreen();
        GoBackToTransactionsScreen();
        break;
    }
    case enTransatcions::eTotalBalances:
        PrintTotalBalancesDashBoard();
        GoBackToTransactionsScreen();
        break;
    case enTransatcions::eMainMenue:
        ShowMainMenue();
        break;
    }
}

void PerfromMainMenueOption(enMenue MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMenue::eShowClientList:
    {
        system("cls");
        PrintClientsDashBoard();
        GoBackToMainMenu();
        break;
    }
    case enMenue::eAddNewClient:
    {
        ShowAddNewClientsScreen();
        GoBackToMainMenu();
        system("cls");
        break;
    }
    case enMenue::eDeleteClient:
        ShowDeleteClientScreen();
        GoBackToMainMenu();
        system("cls");
        break;

    case enMenue::eUpdateClient:
        ShowUpdateClientScreen();
        GoBackToMainMenu();
        system("cls");
        break;

    case enMenue::eFindClient:
        ShowFindClientScreen();
        GoBackToMainMenu();
        system("cls");
        break;

    case enMenue::eTransations:
        ShowTransactionsMenue();
        break;

    case enMenue::eExit:
        ShowEndScreen();
        break;
    }
}

void ShowMainMenue()
{
    system("cls");
    MainMenueScreen();
    PerfromMainMenueOption((enMenue)ReadUserChoice());
}

void ShowTransactionsMenue()
{
    system("cls");
    TransactionsMenueScreen();
    PerformTransactionsOption((enTransatcions)ReadTransactionChoice());
}

int main()
{
    ShowMainMenue();

    return 0;
}
