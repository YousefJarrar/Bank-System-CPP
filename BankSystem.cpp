#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;
const string ClientsFileName = "D://Cpp Project Bank/Clients.txt";

enum enOperationType {eShowList = 1, eAddClient = 2, eDeleteClient = 3,
    eUpdateClient = 4, eFindClient = 5, eTransactionMenu = 6, eExit = 7};
enum enTransactions {eDeposit = 1, eWithdraw = 2, eTotalBalance = 3, eReturn = 4};

struct sClient
{
    string AccountNumber;
    string PinCode;
    string FullName;
    string PhoneNumber;
    double AccountBalance;
    bool MarkForDelete = false;
};

void ReturnToMenu()
{
    cout << "\n\nPress any key to return to menu......";
    system("pause>0");
}

enOperationType ReadMainMenuOP()
{
    int OPType;
    do
    {
        system("cls");
        cout << "======================================================\n";
        cout << "                Main Menu Screen\n";
        cout << "======================================================\n";
        cout << "\t[1] Show Client List.\n";
        cout << "\t[2] Add New Client.\n";
        cout << "\t[3] Delete Client.\n";
        cout << "\t[4] Update Client Info.\n";
        cout << "\t[5] Find Client.\n";
        cout << "\t[6] Transactions.\n";
        cout << "\t[7] Exit.\n";
        cout << "======================================================\n";
        cout << "Choose what do you want to do? [1 to 7]? ";
        cin >> OPType;
    } while (OPType < 1 || OPType > 7);

    return (enOperationType)OPType;
}

enTransactions ReadTransactionsOperation()
{
    int OPType = 4;
    do 
    {
        system("cls");
        cout << "======================================================\n";
        cout << "              Transactions Menu Screen\n";
        cout << "======================================================\n";
        cout << "[1] Deposit.\n";
        cout << "[2] Withdraw.\n";
        cout << "[3] Total Balances.\n";
        cout << "[4] Main menu.\n";
        cout << "======================================================\n";
        cout << "Choose what do you want to do? [1 to 4]? ";
        cin >> OPType;
    } while (OPType > 4 || OPType < 1);

    return (enTransactions)OPType;
}

void PrintClientCard(sClient Client)
{
    cout << "\nThe following are client details:\n";
    cout << "-------------------------------------\n";
    cout << "Account Number : " << Client.AccountNumber << endl;
    cout << "Pin Code       : " << Client.PinCode << endl;
    cout << "Name           : " << Client.FullName << endl;
    cout << "Phone          : " << Client.PhoneNumber << endl;
    cout << "Account Balance: " << Client.AccountBalance << endl;
    cout << "-------------------------------------\n";
}

string ReadAccountNumber()
{
    string AccountNumber = "";
    cout << "Please enter account number? ";
    cin >> AccountNumber;
    return AccountNumber;
}

string ConvertRecordToLine(sClient Client, string Seprator = "#//#")
{
    string Line = "";

    Line = Client.AccountNumber + Seprator;
    Line += Client.PinCode + Seprator;
    Line += Client.FullName + Seprator;
    Line += Client.PhoneNumber + Seprator;
    Line += to_string(Client.AccountBalance);

    return Line;
}

vector <string> SplitString(string S1, string Seprator = "#//#")
{
    short Pos;
    string sWord = "";
    vector <string> vString;

    while ((Pos = S1.find(Seprator)) != string::npos)
    {
        sWord = S1.substr(0, Pos);

        if (sWord != "")
            vString.push_back(sWord);

        S1.erase(0, Pos + Seprator.length());
    }

    if(S1 != "")
        vString.push_back(S1);


    return vString;
}

sClient ConvertLineToRecord(string Line)
{
    vector <string> vString = SplitString(Line);
    sClient Client;

    Client.AccountNumber = vString[0];
    Client.PinCode = vString[1];
    Client.FullName = vString[2];
    Client.PhoneNumber = vString[3];
    Client.AccountBalance = stod(vString[4]);

    return Client;
}

vector <sClient> ReadClientsFromFile(string FileName = ClientsFileName)
{
    fstream MyFile;
    vector <sClient> vClients;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        while (getline(MyFile, Line))
        {
            vClients.push_back(ConvertLineToRecord(Line));
        }

        MyFile.close();
    }

    return vClients;
}

bool FindClientByAccountNumber(vector <sClient> &vClients, string AccountNumber, sClient &Client)
{

    for (sClient &C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }

    return false;
}

void PrintClientRecord(sClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(30) << left << Client.FullName;
    cout << "| " << setw(15) << left << Client.PhoneNumber;
    cout << "| " << setw(10) << left << Client.AccountBalance;
    cout << "\n";
}

void PrintAllClientsDataScreen(vector <sClient> &vClients)
{ 
    cout << "\t\t\t\tClient List (" << vClients.size() << ") Client(s).\n";
    cout << "_________________________________________________________________________________________\n";
    cout << "| " << setw(15) << left << "Account Number";
    cout << "| " << setw(10) << left << "Pin Code";
    cout << "| " << setw(30) << left << "Client Name";
    cout << "| " << setw(15) << left << "Phone Number";
    cout << "| " << setw(10) << left << "Balance";
    cout << "\n_________________________________________________________________________________________\n\n";
    for (sClient& Client : vClients)
    {
        PrintClientRecord(Client);
    }
    cout << "_________________________________________________________________________________________\n";
    ReturnToMenu();
}

sClient EnterNewClientData(vector <sClient> &vClients)
{
    sClient Client;
  
    cout << "Enter Account Number? ";
    getline(cin >>ws, Client.AccountNumber);

    while (FindClientByAccountNumber(vClients, Client.AccountNumber, Client))
    {
        cout << "Client with [" << Client.AccountNumber << "] already exists, enter another account number? ";
        getline(cin, Client.AccountNumber);
    }
    
    cout << "Enter Pin Code? ";
    getline(cin, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.FullName);
    cout << "Enter Phone? ";
    getline(cin, Client.PhoneNumber);
    cout << "Enter Account Balance? ";
    cin >> Client.AccountBalance;

    return Client;
}

void AddClient(vector <sClient>& vClients, string FileName = ClientsFileName)
{
    fstream MyFile;
    sClient Client;

    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        Client = EnterNewClientData(vClients);
        MyFile << ConvertRecordToLine(Client) << endl;
        MyFile.close();
        vClients.push_back(Client);
    }
}

void AddClientsToFileScreen(vector <sClient> &vClients, string FileName = ClientsFileName)
{
    cout << "======================================================\n";
    cout << "                   Add Clients Screen\n";
    cout << "======================================================\n";

    char AddMore = 'y';
    do
    {
        AddClient(vClients, FileName);
        
        cout << "Client added successfully, do you want to add more clients? Y/N? ";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');

    ReturnToMenu();
}

void MarkClientForDelete(vector <sClient>& vClients, string AccountNumber)
{
    for (sClient& C : vClients)
    {
        if (AccountNumber == C.AccountNumber)
        {
            C.MarkForDelete = true;
            return;
        }
    }
}

void AddAllClientsToFile(vector <sClient> &vClients, string FileName = ClientsFileName)
{
    fstream MyFile;

    MyFile.open(FileName, ios::out);

    if (MyFile.is_open())
    {
        string DataLine = "";
        for (sClient& Client : vClients)
        {
            if (!Client.MarkForDelete)
            {
                DataLine = ConvertRecordToLine(Client);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
}

void DeleteClient(vector <sClient>& vClients, string AccountNumber)
{
    MarkClientForDelete(vClients, AccountNumber);
    AddAllClientsToFile(vClients);
    vClients = ReadClientsFromFile();
    cout << "\n\nClient deleted successfully.\n";
}

void DeleteClientFromFileScreen(vector <sClient> &vClients)
{
    cout << "======================================================\n";
    cout << "                 Delete Clients Screen\n";
    cout << "======================================================\n";

    string AccountNumber = ReadAccountNumber();
    sClient Client;
    char ConfirmDelete = 'y';// didn't certian of confirm delete on single function or here
    if (FindClientByAccountNumber(vClients, AccountNumber, Client))
    {
        PrintClientCard(Client);
        cout << "Are you sure you want to delete this client? Y/N? ";
        cin >> ConfirmDelete;
        if(toupper(ConfirmDelete) == 'Y')
        {
            DeleteClient(vClients, AccountNumber);
        }
    }

    else
    {
        cout << "Account [" << AccountNumber << "] doesn't found\n";
    }

    ReturnToMenu();
}

void UpdateClientDataByAccountNumber(sClient &Client)
{
    cout << "Enter Pin Code? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.FullName);
    cout << "Enter Phone? ";
    getline(cin, Client.PhoneNumber);
    cout << "Enter Account Balance?";
    cin >> Client.AccountBalance;
}

void UpdateClientInfoScreen(vector <sClient> &vClients)
{
    string AccountNumber = ReadAccountNumber();
    sClient Client;
    char ConfirmUpdate = 'y';
    if (FindClientByAccountNumber(vClients, AccountNumber, Client))
    {
        PrintClientCard(Client);
        cout << "Are you sure you want to update this client? Y/N? ";
        cin >> ConfirmUpdate;
        if (toupper(ConfirmUpdate) == 'Y')
        {
            
            for (sClient& C : vClients)
            {
                if(C.AccountNumber == AccountNumber)
                {
                    UpdateClientDataByAccountNumber(C);
                    break;
                }
            }

            AddAllClientsToFile(vClients);
            cout << "\n\nClient Updated successfully.\n";
        }
    }

    else
    {
        cout << "Account [" << AccountNumber << "] doesn't found\n";
    }
    ReturnToMenu();
}

void FindClientScreen(vector <sClient> &vClients)
{
    string AccountNumber = ReadAccountNumber();
    sClient Client;

    if (FindClientByAccountNumber(vClients, AccountNumber, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nClient Found successfully.\n";
    }
    else
    {
        cout << "Account [" << AccountNumber << "] doesn't found\n";
    }

    ReturnToMenu();
}

void PrintEndProgramScreen()
{
    
    cout << "-------------------------------------------\n";
    cout << "            Program Ends :-)\n";
    cout << "-------------------------------------------\n";

    system("pause>0");
}

void MakeTransactionToAccount(sClient& Client, double TransactionMoney, bool IsDeposit = false)
{
    char Confirm = 'y';

    cout << "Are you sure you want to perform this transaction? Y/N? ";
    cin >> Confirm;
    if (toupper(Confirm) == 'Y')
    {
        if(IsDeposit)
            Client.AccountBalance += TransactionMoney;
        else
        {
            Client.AccountBalance -= TransactionMoney;
        }

        cout << "Transaction completed new balance is " << Client.AccountBalance << endl;
    }
}

void DepositToClient(sClient &Client)
{
    double DepoAmount = 0;
    

    do
    {
        cout << "\nPlease enter deposit amount? ";
        cin >> DepoAmount;
    } while (DepoAmount <= 0);

    MakeTransactionToAccount(Client, DepoAmount, true);
}

void AccountDepositScreen(vector <sClient>& vClients)
{
    cout << "-------------------------------------------\n";
    cout << "            Deposit Screen :-)\n";
    cout << "-------------------------------------------\n";

    string AccountNumber = ReadAccountNumber();
    sClient Client;

    if (FindClientByAccountNumber(vClients, AccountNumber, Client))
    {
        PrintClientCard(Client);
        for (sClient& C : vClients)
        {
            if (C.AccountNumber == Client.AccountNumber)
            {
                DepositToClient(C);
                break;
            }
        }
        AddAllClientsToFile(vClients);
    }

    else
    {
        cout << "Account [" << AccountNumber << "] doesn't found\n";
    }

    ReturnToMenu();
}

void WithdrawFromClient(sClient& Client)
{
    double WithdrawAmount = 0;

    do
    {
        cout << "\nPlease enter withdraw amount? ";
        cin >> WithdrawAmount;

        if (WithdrawAmount <= 0)
            cout << "Can't withdraw less than or equal 0, please enter valid number.\n";
        else if (WithdrawAmount > Client.AccountBalance)
            cout << "Amount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
        
    }while (WithdrawAmount > Client.AccountBalance || WithdrawAmount <= 0);

    MakeTransactionToAccount(Client, WithdrawAmount);
}

void AccountWithdrawScreen(vector <sClient>& vClients)
{
    cout << "-------------------------------------------\n";
    cout << "            Withdraw Screen :-)\n";
    cout << "-------------------------------------------\n";

    string AccountNumber = ReadAccountNumber();
    sClient Client;

    if (FindClientByAccountNumber(vClients, AccountNumber, Client))
    {
        PrintClientCard(Client);
        for (sClient& C : vClients)
        {
            if(C.AccountNumber == Client.AccountNumber)
            {
                WithdrawFromClient(C);
                break;
            }

        }
        AddAllClientsToFile(vClients);
    }

    else
    {
        cout << "Account [" << AccountNumber << "] doesn't found\n";
    }

    ReturnToMenu();
}

void PrintClientBalanceScreen(sClient &Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(35) << left << Client.FullName;
    cout << "| " << setw(35) << left << Client.AccountBalance;
    cout << "\n";
}

void TotalBalanceScreen(vector <sClient>& vClients)
{
    double TotalBalance = 0;
    cout << "\t\t\tBalances List (" << vClients.size() << ") Client(s).\n";
    cout << "___________________________________________________________________________\n";
    cout << "| " << setw(15) << left << "Account Number";
    cout << "| " << setw(35) << left << "Client Name";
    cout << "| " << setw(35) << left << "Balance";
    cout << "\n___________________________________________________________________________\n";
    for (sClient& Client : vClients)
    {
        PrintClientBalanceScreen(Client);
        TotalBalance += Client.AccountBalance;
    }
    cout << "___________________________________________________________________________\n";
    cout << "\t\t\tTotal Balances = " << TotalBalance << endl;
    ReturnToMenu();
}

void StartTransactionMenu(vector <sClient> &vClients)
{
    enTransactions SelcetedTransaction;

    do
    {
        SelcetedTransaction = ReadTransactionsOperation();

        switch (SelcetedTransaction)
        {
        case enTransactions::eDeposit:
            system("cls");
            AccountDepositScreen(vClients);
            break;
        case enTransactions::eWithdraw:
            system("cls");
            AccountWithdrawScreen(vClients);
            break;
        case enTransactions::eTotalBalance:
            system("cls");
            TotalBalanceScreen(vClients);
            break;
        default:
            system("cls");
        }
    }while (SelcetedTransaction != enTransactions::eReturn);

}

void StartMainMenu()
{
    enOperationType SelectedOperation;
    vector <sClient> vClients = ReadClientsFromFile();
    do
    {
        system("cls");
        SelectedOperation = ReadMainMenuOP();

        switch (SelectedOperation)
        {
        case enOperationType::eShowList:
            system("cls");
            PrintAllClientsDataScreen(vClients);
            break;
        case enOperationType::eAddClient:
            system("cls");
            AddClientsToFileScreen(vClients);
            break;
        case enOperationType::eDeleteClient:
            system("cls");
            DeleteClientFromFileScreen(vClients);
            break;
        case enOperationType::eUpdateClient:
            system("cls");
            UpdateClientInfoScreen(vClients);
            break;
        case enOperationType::eFindClient:
            system("cls");
            FindClientScreen(vClients);
            break;
        case enOperationType::eTransactionMenu:
            system("cls");
            StartTransactionMenu(vClients);
            break;
        default:
            system("cls");
            PrintEndProgramScreen();
            return;
        }

    } while (SelectedOperation != enOperationType::eExit);

}

int main()
{
    StartMainMenu();
}
