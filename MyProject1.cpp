#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <limits>

using namespace std;
const string ClientsFileName = "clients.txt";

struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    int AccountBalance;
    bool MarkForDelete = false;
};

short ReadChoice()
{
    short num;

    cout << " : ";
    cin >> num;

    return num;
}

string ReadAccountNNumber()
{
    string num;

    cout << "enter the account number to find : ";
    cin >> num;

    return num;
}

vector<string> SplitString(string S1, string Delim = " // ")
{
    vector<string> vString;
    short pos = 0;
    string sWord;

    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);

        if (sWord != "")
            vString.push_back(sWord);

        S1.erase(0, pos + Delim.length());
    }

    if (S1 != "")
        vString.push_back(S1);

    return vString;
}

sClient ConvertLinetoRecord(string Line, string Seperator = " // ")
{
    sClient Client;
    vector<string> vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;
}

vector<sClient> LoadCleintsDataFromFile(string FileName)
{
    vector<sClient> vClients;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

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

void PrintClientRecord(sClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintAllClientsData(vector<sClient> vClients)
{
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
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

    for (sClient Client : vClients)
    {
        PrintClientRecord(Client);
        cout << endl;
    }

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
}

sClient ReadClientData()
{
    sClient client;

    cout << "enter account number : ";
    getline(cin >> ws, client.AccountNumber);

    cout << "enter pin code :";
    getline(cin, client.PinCode);

    cout << "enter name :";
    getline(cin, client.Name);

    cout << "enter phone : ";
    getline(cin, client.Phone);

    cout << "enter account balance :";
    cin >> client.AccountBalance;

    return client;
}

string RecordToLine(sClient client, string sperator = " // ")
{

    string s1 = "";

    s1 += client.AccountNumber + sperator;
    s1 += client.PinCode + sperator;
    s1 += client.Name + sperator;
    s1 += client.Phone + sperator;
    s1 += to_string(client.AccountBalance);

    return s1;
}

void AddClientToFile(string FileName, string s1)
{

    fstream MyFile;

    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << s1 << endl;
        MyFile.close();
    }
}

void AddNewClient()
{
    sClient client;
    client = ReadClientData();
    AddClientToFile(ClientsFileName, RecordToLine(client));
}

void MainMenu()
{
    cout << "_______________________________\n\n";
    cout << "           main menu           \n";
    cout << "_______________________________\n\n";
    cout << "      [1] show clients list    \n";
    cout << "      [2] add new client       \n";
    cout << "      [3] delete client        \n";
    cout << "      [4] update client        \n";
    cout << "      [5] find client          \n";
    cout << "      [6] exit                 \n";
    cout << "_______________________________" << endl;
}

void AddClients()
{
    char NewClient = 'y';

    do
    {
        system("clear");

        cout << "adding new clients.. \n\n"<< endl;
        AddNewClient();

        cout << "do u wish to add new clients? (y/n) : ";
        cin >> NewClient;

    } while (toupper(NewClient) == 'Y');
}

void PressAnyButton()
{

    cout << "\n\npress any button to return..";

    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    cin.get();
}

string ConvertRecordToLine(sClient Client, string Seperator = " // ")
{
    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;
}

void PrintClientData(sClient client)
{
    cout << "\nthe following are the client details : \n";
    cout << "\naccount number : " << client.AccountNumber;
    cout << "\npin code     : " << client.PinCode;
    cout << "\nname         : " << client.Name;
    cout << "\nphone        : " << client.Phone;
    cout << "\nbalance      : " << client.AccountBalance << endl;
}

bool FindClientByAccountNumber(string AccountNumber, vector<sClient> vClients, sClient &Client)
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

void SaveCleintsDataToFile(string FileName, vector<sClient> vClients)
{
    fstream MyFile;
    string DataLine;

    MyFile.open(FileName, ios::out);

    if (MyFile.is_open())
    {
        for (sClient &c : vClients)
        {
            if (c.MarkForDelete == false)
            {
                DataLine = ConvertRecordToLine(c);
                MyFile << DataLine << endl;
            }
        }

        MyFile.close();
    }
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

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient> &vClients)
{
    sClient client;
    char Sure = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, client))
    {
        PrintClientData(client);

        cout << "\nare u sure u want to delete the client? (y/n) : ";
        cin >> Sure;

        if (toupper(Sure) == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveCleintsDataToFile(ClientsFileName, vClients);

            vClients = LoadCleintsDataFromFile(ClientsFileName);

            cout << "\nthe client has been deleted.";
            return true;
        }
    }
    else
    {
        cout << "the client with number (" << AccountNumber << ") isn't found.";
        return false;
    }

    return false;
}

sClient ChangeClientRecord(string accountNumber)
{
    sClient client;

    client.AccountNumber = accountNumber;

    cout << "\n\nenter pin code : ";
    getline(cin >> ws, client.PinCode);

    cout << "enter name: ";
    getline(cin, client.Name);

    cout << "enter phone: ";
    getline(cin, client.Phone);

    cout << "enter balance: ";
    cin >> client.AccountBalance;

    return client;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient> &vClients)
{

    sClient client;
    char Sure = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, client))
    {
        PrintClientData(client);

        cout << "\nare u sure u want to update the client? (y/n) : ";
        cin >> Sure;

        if (toupper(Sure) == 'Y')
        {
            for (sClient &c : vClients)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c = ChangeClientRecord(AccountNumber); // since the vClient is & it will change
                    break;                                 // to exit from for loop
                }
            }

            SaveCleintsDataToFile(ClientsFileName, vClients);

            cout << "the data has been updated.. \n";
            return true;
        }
    }
    else
    {
        cout << "the client with number (" << AccountNumber << ") isn't found.";
        return false;
    }

    return false;
}

void DoActionByNum(short num)
{

    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    switch (num)
    {
    case 1:
    {
        system("clear");

        PrintAllClientsData(vClients);

        PressAnyButton();
        break;
    }
    case 2:
    {
        system("clear");

        AddClients();

        PressAnyButton();
        break;
    }
    case 3:
    {
        system("clear");

        string AccountNumber = ReadAccountNNumber();

        DeleteClientByAccountNumber(AccountNumber, vClients);

        PressAnyButton();
        break;
    }
    case 4:
    {
        system("clear");

        string AccountNumber = ReadAccountNNumber();

        UpdateClientByAccountNumber(AccountNumber, vClients);

        PressAnyButton();
        break;
    }
    case 5:
    {
        system("clear");

        sClient client;

        string AccountNumber = ReadAccountNNumber();

        if (FindClientByAccountNumber(AccountNumber, vClients, client))
            PrintClientData(client);
        else
            cout << "the client with number (" << AccountNumber << ") isn't found\n";

        PressAnyButton();
        break;
    }
    }
}

void start()
{

    short UserChoice = 1;

    do
    {
        system("clear");

        MainMenu();
        UserChoice = ReadChoice();
        DoActionByNum(UserChoice);

    } while (UserChoice != 6);
}

int main()
{
    start();

    return 0;
}