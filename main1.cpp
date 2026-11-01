#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;
const string ClientsFileName = "Clients.txt";

const string UsersFileName = "User.txt";

string GlobalUserName = "";
string GlobalPassword = "";

void ShowMainMenue();

void ShowTransactionMenue();

void ShowManageUsersMenue();

void Login();

struct stPermission{
    short ListClients = 1;
    short AddNewClient = 2;
    short DeleteClient = 4;
    short UpdateClient = 8;
    short FindClient = 16;
    short Transaction =32;
    short Management = 64;
};

struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0;
    bool MarkForDelete = false;
};

struct stUser
{
    string UserName;
    string Password;
    int Permission = 0;
    bool MarkForDelete = false;
};

vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord; // define a string variable
    // use find() function to get the position of the delimiters
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos); // store the word
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + Delim.length()); /* erase() until
        positon and move to next word. */
    }
    if (S1 != "")
    {
        vString.push_back(S1); // it adds last word of the string.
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
    Client.AccountBalance = stod(vClientData[4]); // cast string to double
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

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
    vector<sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in); // read Mode
    if (MyFile.is_open())
    {
        string Line;
        sClient Client;
        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return false;
}

sClient ReadNewClient()
{
    sClient Client;
    cout << "Enter Account Number? ";
    // Usage of std::ws will extract allthe whitespace character
    getline(cin >> ws, Client.AccountNumber);
    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
    {
        cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number ? ";
        getline(cin >> ws, Client.AccountNumber);
    }
    cout << "Enter PinCode? ";
    getline(cin, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client;
}

vector<sClient> LoadCleintsDataFromFile(string FileName)
{
    vector<sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in); // read Mode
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

void PrintClientRecordLine(sClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void ShowAllClientsScreen()
{
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")  Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else
        for (sClient Client : vClients)
        {
            PrintClientRecordLine(Client);
            cout << endl;
        }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
}

void PrintClientCard(sClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "-----------------------------------";
    cout << "\nAccout Number: " << Client.AccountNumber;
    cout << "\nPin Code : " << Client.PinCode;
    cout << "\nName : " << Client.Name;
    cout << "\nPhone : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
    cout << "\n-----------------------------------\n";
}

bool FindClientByAccountNumber(string AccountNumber, vector<sClient> vClients, sClient &Client)
{
    for (sClient C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;
    Client.AccountNumber = AccountNumber;
    cout << "\n\nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<sClient> &vClients)
{
    for (sClient &C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

vector<sClient> SaveCleintsDataToFile(string FileName, vector<sClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out); // overwrite
    string DataLine;
    if (MyFile.is_open())
    {
        for (sClient C : vClients)
        {
            if (C.MarkForDelete == false)
            {
                // we only write records that are not marked for
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vClients;
}

void AddDataLineToFile(string FileName, string stDataLine)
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
    sClient Client;
    Client = ReadNewClient();
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddNewClients()
{
    char AddMore = 'Y';
    do
    {
        // system("cls");
        cout << "Adding New Client:\n\n";
        AddNewClient();
        cout << "\nClient Added Successfully, do you want to add more clients? Y / N? ";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient> &vClients)
{
    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want delete this client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveCleintsDataToFile(ClientsFileName, vClients);
            // Refresh Clients
            vClients = LoadCleintsDataFromFile(ClientsFileName);
            cout << "\n\nClient Deleted Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
    }
    return false;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient> &vClients)
{
    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want update this client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            for (sClient &C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveCleintsDataToFile(ClientsFileName, vClients);
            cout << "\n\nClient Updated Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber
             << ") is Not Found!";
    }
    return false;
}

double ReadAmount(string Message)
{
    double amount;
    do
    {
        cout << Message;
        cin >> amount;
    } while (amount <= 0);
    return amount;
}

void Deposit(string AccountNumber)
{
    sClient Client;
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    double amount;
    char SureAdd = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);
        amount = ReadAmount("\nPlease enter deposit amount? ");

        cout << "\nAre you sure you want perform this transaction? y/n? ";
        cin >> SureAdd;
        if (toupper(SureAdd) == 'Y')
        {
            for (sClient &C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C.AccountBalance += amount;
                    break;
                }
            }
        SaveCleintsDataToFile(ClientsFileName, vClients);
        cout<<"\nThe process completed successfully...\n";
        }
        
    }
    else
    {
        cout << "\nClien with [" << AccountNumber << "] does not exist.\n";
        cout << "\nPlease enter Account Number? ";
        cin >> AccountNumber;
        Deposit(AccountNumber);
    }
}

double TotalBalancesF(vector<sClient> vClients)
{
    double TotalBalances = 0.00;
    for (sClient &C : vClients)
    {
        TotalBalances += C.AccountBalance;
    }
    return TotalBalances;
}

void PrintClientRecrdlineForTotalBalancesOnly(sClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void ShowTotalBalances()
{
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")  Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else
        for (sClient Client : vClients)
        {
            PrintClientRecrdlineForTotalBalancesOnly(Client);
            cout << endl;
        }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    double TotalBalances = TotalBalancesF(vClients);
    cout << "\n\t\t\t\t\tTotal Balances = " << TotalBalances << endl;
}

void WithDraw(string AccountNumber)
{
    sClient Client;
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    double amount;
    char SureDraw = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);
        amount = ReadAmount("\nPlease enter withdraw amount? ");
        for (sClient &C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {

                while (C.AccountBalance < amount)
                {
                    cout << "\nAmount Exceeds the balance, you can wuth draw up to : " << C.AccountBalance;
                    amount = ReadAmount("\nPlease enter withdraw amount? ");
                }
                C.AccountBalance -= amount;
                break;
            }
        }
        cout << "\nAre you sure you want perform this transaction? y/n? ";
        cin >> SureDraw;
        if (toupper(SureDraw) == 'Y')
        {
            SaveCleintsDataToFile(ClientsFileName, vClients);
            cout<<"\nThe process completed successfully...\n";
        }  
    }
    else
    {
        cout << "\nClien with [" << AccountNumber << "] does not exist.\n";
        cout << "\nPlease enter Account Number? ";
        cin >> AccountNumber;
        WithDraw(AccountNumber);
    }
}

stUser ConvertLinetoRecordForUser(string Line, string Seperator = "#//#")
{
    stUser User;
    vector<string> vUserData;
    vUserData = SplitString(Line, Seperator);
    User.UserName = vUserData[0];
    User.Password = vUserData[1];
    User.Permission = stoi(vUserData[2]);
    return User;
}

string ConvertRecordToLine(stUser User, string Seperator = "#//#")
{
    string stUserRecord = "";
    stUserRecord += User.UserName + Seperator;
    stUserRecord += User.Password + Seperator;
    stUserRecord += to_string(User.Permission);
    return stUserRecord;
}

bool UserExistsByUserName(string UserName, string FileName)
{
    vector<stUser> vUser;
    fstream MyFile;
    MyFile.open(FileName, ios::in); // read Mode
    if (MyFile.is_open())
    {
        string Line;
        stUser User;
        while (getline(MyFile, Line))
        {
            User = ConvertLinetoRecordForUser(Line);
            if (User.UserName == UserName)
            {
                MyFile.close();
                return true;
            }
            vUser.push_back(User);
        }
        MyFile.close();
    }
    return false;
}

vector<stUser> LoadUsersDataFromFile(string FileName)
{
    vector<stUser> vUsers;
    fstream MyFile;
    MyFile.open(FileName, ios::in); // read Mode
    if (MyFile.is_open())
    {
        string Line;
        stUser User;
        while (getline(MyFile, Line))
        {
            User = ConvertLinetoRecordForUser(Line);
            vUsers.push_back(User);
        }
        MyFile.close();
    }
    return vUsers;
}

void PrintUserRecordLine(stUser User)
{
    cout << "| " << setw(15) << left << User.UserName;
    cout << "| " << setw(10) << left << User.Password;
    cout << "| " << setw(15) << left << User.Permission;
}

void ShowAllUsersScreen()
{
    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    cout << "\n\t\t\t\t\tUsers List (" << vUsers.size() << ")  User(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    cout << "| " << left << setw(15) << "suer Name";
    cout << "| " << left << setw(10) << "Password";
    cout << "| " << left << setw(15) << "Permission";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    if (vUsers.size() == 0)
        cout << "\t\t\t\tNo Users Available In the System!";
    else
        for (stUser User : vUsers)
        {
            PrintUserRecordLine(User);
            cout << endl;
        }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
}

string ReadUserName()
{
    string UserName = "";
    cout << "\nPlease enter Username? ";
    getline(cin >> ws,UserName);
    return UserName;
}

void PrintUserCard(stUser User)
{
    cout << "\nThe following are the User details:\n";
    cout << "-----------------------------------";
    cout << "\nUser Name: " << User.UserName;
    cout << "\nPassword : " << User.Password;
    cout << "\nPermission : " << User.Permission;
    cout << "\n-----------------------------------\n";
}

bool MarkUserForDeleteByUserName(string UserName, vector<stUser> &vUsers)
{
    for (stUser &U : vUsers)
    {
        if (U.UserName == UserName)
        {
            U.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

vector<stUser> SaveUsersDataToFile(string FileName, vector<stUser> vUsers)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out); // overwrite
    string DataLine;
    if (MyFile.is_open())
    {
        for (stUser U : vUsers)
        {
            if (U.MarkForDelete == false)
            {
                // we only write records that are not marked for
                DataLine = ConvertRecordToLine(U);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vUsers;
}

bool FindUserByUserNameAndPassword(string UserName, string Password, stUser &User)
{
    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    for (stUser U : vUsers)
    {
        if (U.UserName == UserName && U.Password == Password)
        {
            User = U;
            return true;
        }
    }
    return false;
}

bool FindUserByUserName(string UserName, const vector<stUser> &vUsers, stUser &User)
{
    for (const stUser &U : vUsers)
        if (U.UserName == UserName)
        {
            User = U;
            return true;
        }
    return false;
}

bool DeleteUserByUserName(string UserName, vector<stUser> &vUsers)
{
    stUser User;
    char Answer = 'n';
    if (FindUserByUserName(UserName,vUsers, User))
    {
        if(UserName == "admin")
        {
            cout<<"\n\nYou cannot Delete This User.";
        }else{
        PrintUserCard(User);
        cout << "\n\nAre you sure you want delete this User? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkUserForDeleteByUserName(UserName, vUsers);
            SaveUsersDataToFile(UsersFileName, vUsers);
            // Refresh Clients
            vUsers = LoadUsersDataFromFile(UsersFileName);
            cout << "\n\nUser Deleted Successfully.";
            return true;
        }
    }
    }
    else
    {
        cout << "\nUser with User Name (" << UserName << ") is Not Found!";
    }
    return false;
}

void ReadUserPermission(stUser &User)
{
    char answer = 'n';
    stPermission Permission;
    User.Permission = 0;
    cout << "\nDo you want to give full access? y/n? ";
    cin >> answer;

    if(toupper(answer) == 'Y')
    {
    User.Permission = (User.Permission | Permission.AddNewClient | Permission.DeleteClient | Permission.FindClient | Permission.ListClients | Permission.Management | Permission.Transaction | Permission.UpdateClient);
    }
    else{
        cout << "\nDo you want to give access to :";
        cout << "\nShow Client List? y/n? ";
        cin >> answer;
        if(toupper(answer) == 'Y')
        User.Permission = User.Permission | Permission.ListClients;

        cout << "\nAdd New Client ? y/n? ";
        cin >> answer;
        if(toupper(answer) == 'Y')
        User.Permission |= Permission.AddNewClient;

        cout << "\nDelete Client ? y/n? ";
        cin >> answer;
        if(toupper(answer) == 'Y')
        User.Permission |= Permission.DeleteClient;

        cout << "\nUpdate Client ? y/n? ";
        cin >> answer;
        if(toupper(answer) == 'Y')
        User.Permission |= Permission.UpdateClient;

        cout << "\nFind Client ? y/n? ";
        cin >> answer;
        if(toupper(answer) == 'Y')
        User.Permission |= Permission.FindClient;

        cout << "\nTransactions? y/n? ";
        cin >> answer;
        if(toupper(answer) == 'Y')
        User.Permission |= Permission.Transaction;

        cout << "\nManage User? y/n? ";
        cin >> answer;
        if(toupper(answer) == 'Y')
        User.Permission |= Permission.Management;
    }
}

stUser ChangeUserRecord(string UserName)
{
    stUser User;
    User.UserName = UserName;
    cout << "\n\nEnter password? ";
    getline(cin >> ws, User.Password);
    ReadUserPermission(User);
    return User;
}

bool UpdateUserByUsername(string UserName, vector<stUser> &vUsers)
{
    stUser User;
    char Answer = 'n';
    if (FindUserByUserName(UserName, vUsers, User))
    {
        if(User.UserName == "admin")
        {
            cout<<"\n\nYou cannot Update This User.";
        }
        else{
        PrintUserCard(User);
        cout << "\n\nAre you sure you want update this user? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            for (stUser &U : vUsers)
            {
                if (U.UserName == UserName)
                {
                    U = ChangeUserRecord(UserName);
                    break;
                }
            }
            SaveUsersDataToFile(UsersFileName, vUsers);
            cout << "\n\nUser Updated Successfully.";
            return true;
        }
    }
}
    else
    {
        cout << "\nUser with Account Number (" << UserName << ") is Not Found!";
    }

    return false;
}

stUser ReadNewUser()
{
    stUser User;
    cout << "\nEnter Username? ";
    cin >> User.UserName;
    cout << "\nEnter Password? ";
    cin >> User.Password;
    ReadUserPermission(User);
    return User;
}

void AddNewUser()
{
    stUser User;
    User = ReadNewUser();
    AddDataLineToFile(UsersFileName, ConvertRecordToLine(User));
}

void AddNewUsers()
{
    char AddMore = 'Y';
    do
    {
        // system("cls");
        cout << "Adding New User:\n\n";
        AddNewUser();
        cout << "\nUser Added Successfully, do you want to add more Users? Y / N? ";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');
}

string ReadClientAccountNumber()
{
    string AccountNumber = "";
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;
}

void ShowDeleteClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n-----------------------------------\n";
    vector<sClient> vClients =
        LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-----------------------------------\n";
    vector<sClient> vClients =
        LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowAddNewClientsScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New Clients Screen";
    cout << "\n-----------------------------------\n";
    AddNewClients();
}

void ShowFindClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-----------------------------------\n";
    vector<sClient> vClients =
        LoadCleintsDataFromFile(ClientsFileName);
    sClient Client;
    string AccountNumber = ReadClientAccountNumber();
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
        PrintClientCard(Client);
    else
        cout << "\nClient with Account Number[" << AccountNumber << "] is not found!";
}

void ShowDepositScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDeposit Screen";
    cout << "\n-----------------------------------\n";
    Deposit(ReadClientAccountNumber());
}

void showWithDrawScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tWithDraw Screen";
    cout << "\n-----------------------------------\n";
    WithDraw(ReadClientAccountNumber());
}

void showTotalBalancesScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tTotal Balances Screen";
    cout << "\n-----------------------------------\n";
    ShowTotalBalances();
}

void ShowEndScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n-----------------------------------\n";
}

void ShowListUsersScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tList Users Screen";
    cout << "\n-----------------------------------\n";
    ShowAllUsersScreen();
}

void ShowAddNewUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New User Screen";
    cout << "\n-----------------------------------\n";
    AddNewUsers();
}

void ShowDeleteUerScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDelete User Screen";
    cout << "\n-----------------------------------\n";
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string UserName = ReadUserName();
    DeleteUserByUserName(UserName,vUsers);
}

void ShowUpdateUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate User Screen";
    cout << "\n-----------------------------------\n";
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string UserName = ReadUserName();
    UpdateUserByUsername(UserName,vUsers);
}

void ShowFindUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tFind User Screen";
    cout << "\n-----------------------------------\n";
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    stUser User;
    string UserName = ReadUserName();
    if (FindUserByUserName(UserName,vUsers, User))
        PrintUserCard(User);
    else
        cout << "\nUser with Account Number[" << UserName << "] is not found!";
}

enum enMainMenueOptions
{
    eListClients = 1,
    eAddNewClient = 2,
    eDeleteClient = 3,
    eUpdateClient = 4,
    eFindClient = 5,
    eTransaction =6,
    eManageUsers = 7,
    eLogout = 8
};

enum enTransactionMenueOptions
{
    eDeposit = 1,
    eWithDraw = 2,
    eTotalbalances = 3,
    emainMenue = 4
};

enum enManageUsersMenueOptions
{
    eListUsers = 1,
    eAddNewUser = 2,
    eDeleteUser = 3,
    eUpdateUser = 4,
    eFindUser = 5,
    eMaineMenue = 6
};

bool CheckPermissionInMainMenue(int PermissionUser,enMainMenueOptions MainMenueOptions)
{
    stPermission Permission;
    switch(MainMenueOptions)
    {
        case enMainMenueOptions::eListClients:
        {
            return ((PermissionUser & Permission.ListClients) == Permission.ListClients)? true:false;
        }
         case enMainMenueOptions::eAddNewClient:
        {
            return ((PermissionUser & Permission.AddNewClient) == Permission.AddNewClient)? true:false;
        }
         case enMainMenueOptions::eDeleteClient:
        {
            return ((PermissionUser & Permission.DeleteClient) == Permission.DeleteClient)? true:false;
        }
         case enMainMenueOptions::eUpdateClient:
        {
            return ((PermissionUser & Permission.UpdateClient) == Permission.UpdateClient)? true:false;
        }
         case enMainMenueOptions::eFindClient:
        {
            return ((PermissionUser & Permission.FindClient) == Permission.FindClient)? true:false;
        }
         case enMainMenueOptions::eTransaction:
        {
            return ((PermissionUser & Permission.Transaction) == Permission.Transaction)? true:false;
        }
         case enMainMenueOptions::eManageUsers:
        {
            return ((PermissionUser & Permission.Management) == Permission.Management)? true:false;
        }
    }
    return 0;
}

void GoBackToMainMenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    ShowMainMenue();
}

void GoBackTotransactionMenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    ShowTransactionMenue();
}

void GoBackToManageUserMenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    ShowManageUsersMenue();
}

short ReadMainMenueOption()
{
    cout << "Choose what do you want to do? [1 to 8]? ";
    short Choice = 0;
    cin >> Choice;
    return Choice;
}

short ReadTransactionMenueOption()
{
    cout << "Choose what do you want to do? [1 to 4]? ";
    short Choice = 0;
    cin >> Choice;
    return Choice;
}

short ReadManageUserMenueOption()
{
    cout << "Choose what do you want to do? [1 to 6]? ";
    short Choice = 0;
    cin >> Choice;
    return Choice;
}

void AccessDeniedScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "Access Denied,\nYou don't have permission to do this,\nPlease conact your admin.";
    cout << "\n-----------------------------------\n";
}

void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
    int Permission = 0;
    stUser User;
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    FindUserByUserName(GlobalUserName,vUsers,User);
    Permission = User.Permission;
    switch (MainMenueOption)
    {
    case enMainMenueOptions::eListClients:
    {
        system("cls");
        if(CheckPermissionInMainMenue(Permission,enMainMenueOptions::eListClients))
        {
        ShowAllClientsScreen();
        }
        else{
            AccessDeniedScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eAddNewClient:
    {
        system("cls");
        if(CheckPermissionInMainMenue(Permission,enMainMenueOptions::eAddNewClient))
        {
        ShowAddNewClientsScreen();
        }else{
            AccessDeniedScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eDeleteClient:
    {
        system("cls");
        if(CheckPermissionInMainMenue(Permission,enMainMenueOptions::eDeleteClient))
        {
        ShowDeleteClientScreen();
         }else{
            AccessDeniedScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eUpdateClient:
    {
        system("cls");
        if(CheckPermissionInMainMenue(Permission,enMainMenueOptions::eUpdateClient))
        {
        ShowUpdateClientScreen();
        }else{
            AccessDeniedScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eFindClient:
    {
        system("cls");
        if(CheckPermissionInMainMenue(Permission,enMainMenueOptions::eFindClient))
        {
        ShowFindClientScreen();
        }else{
            AccessDeniedScreen();
        }
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eTransaction:
    {
        system("cls");
        if(CheckPermissionInMainMenue(Permission,enMainMenueOptions::eTransaction))
        {
        ShowTransactionMenue();
        }else{
            AccessDeniedScreen();
            GoBackToMainMenue();
        }
        
        break;
    }
    case enMainMenueOptions::eManageUsers:
    {
        system("cls");
        if(CheckPermissionInMainMenue(Permission,enMainMenueOptions::eManageUsers))
        {
        ShowManageUsersMenue();
        }else{
            AccessDeniedScreen();
            GoBackToMainMenue();
        }
        break;
    }
    case enMainMenueOptions::eLogout:
    {
        system("cls");
        Login();
        break;
    }
}
}
void PerfromTransactionMenueOption(enTransactionMenueOptions TransactionMenueOption)
{
    switch(TransactionMenueOption)
    {
        case enTransactionMenueOptions::eDeposit:
        {
            system("cls");
            ShowDepositScreen();
            GoBackTotransactionMenue();
            break;
        }
        case enTransactionMenueOptions::eWithDraw:
        {
            system("cls");
            showWithDrawScreen();
            GoBackTotransactionMenue();
            break;
        }
        case enTransactionMenueOptions::eTotalbalances:
        {
            system("cls");
            showTotalBalancesScreen();
            GoBackTotransactionMenue();
            break;
        }
        case enTransactionMenueOptions::emainMenue:
        {
            ShowMainMenue();
            break;
        }
    }
}

void PerfromManageUserMenueOption(enManageUsersMenueOptions ManageUsersMenueOptions)
{
    switch(ManageUsersMenueOptions)
    {
        case enManageUsersMenueOptions::eListUsers:
        {
            system("cls");
            ShowListUsersScreen();
            GoBackToManageUserMenue();
            break;
        }
        case enManageUsersMenueOptions::eAddNewUser:
        {
            system("cls");
            ShowAddNewUserScreen();
            GoBackToManageUserMenue();
            break;
        }
        case enManageUsersMenueOptions::eDeleteUser:
        {
            system("cls");
            ShowDeleteUerScreen();
            GoBackToManageUserMenue();
            break;
        }
        case enManageUsersMenueOptions::eUpdateUser:
        {
            system("cls");
            ShowUpdateUserScreen();
            GoBackToManageUserMenue();
            break;
        }
        case enManageUsersMenueOptions::eFindUser:
        {
            system("cls");
            ShowFindUserScreen();
            GoBackToManageUserMenue();
            break;
        }
        case enManageUsersMenueOptions::eMaineMenue:
        {
            system("cls");
            ShowMainMenue();
            break;
        }
    }
}

void ShowMainMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transaction.\n";
    cout << "\t[7] Manage Users.\n";
    cout << "\t[8] Logout.\n";
    cout << "===========================================\n";
    PerfromMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}

void ShowTransactionMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tTransaction Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] WithDraw.\n";
    cout << "\t[3] Total Balances.\n";
    cout << "\t[4] Main Menue.\n";
    cout << "===========================================\n";
    PerfromTransactionMenueOption(enTransactionMenueOptions(ReadTransactionMenueOption()));

}

void ShowManageUsersMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tManage Users Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] List Users.\n";
    cout << "\t[2] Add New User.\n";
    cout << "\t[3] Delete User.\n";
    cout << "\t[4] Update User.\n";
    cout << "\t[5] Find User.\n";
    cout << "\t[6] Main Menue.\n";
    cout << "===========================================\n";
    PerfromManageUserMenueOption(enManageUsersMenueOptions(ReadManageUserMenueOption()));
}

void ShowLoginScreen()
{
    system("cls");
    cout << "\n-----------------------------------\n";
    cout << "\tLogin Screen";
    cout << "\n-----------------------------------\n";
}

void Login()
{
    ShowLoginScreen();
    stUser User;
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    cout<<"Enter Username? ";
    getline(cin >> ws,User.UserName);
    cout<<"Enter Password? ";
    getline(cin,User.Password);
    while(!FindUserByUserNameAndPassword(User.UserName,User.Password,User))
    {
    cout << "Invalid Username/Password\n";
    cout<<"Enter Username? ";
    getline(cin >> ws,User.UserName);
    cout<<"Enter Password? ";
    getline(cin,User.Password);
    }
    GlobalUserName = User.UserName;
    GlobalPassword = User.Password;
    ShowMainMenue();
}
int main()
{
    Login();
    return 0;
}