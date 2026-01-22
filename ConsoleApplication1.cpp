#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

const string seperator = "-";
const string FileName = "ClientFile.txt";

struct SClient {
    string AccountNumber;
    string PassCode;
    string AccoutName;
    string AccountPhone;
    double AccountBalance;
    bool   DeleteFlag = false;
};
SClient client;
enum Page { mainMenu = 0, ShowClient = 1, AddNew = 2, Delete = 3, Update = 4, Exit = 5 };

void Header(string Title, short Space) {
    cout << "====================================" << endl;
    cout << setw(Space) << right << Title << endl;
    cout << "====================================" << endl;
}
void PressAnyKeyToMenu() {
    cout << "\n\nPress any key to return to the main menu...";
#ifdef _WIN32
    system("pause >nul");
    system("cls");
#else
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
#endif
}
void MainMenu() {
    Header("Main Menu", 20);
    cout << "[1] Show Client List " << endl;
    cout << "[2] Add New Client  " << endl;
    cout << "[3] Delete Client  " << endl;
    cout << "[4] Update Client Info " << endl;
    cout << "[5] Exit " << endl;
}

vector<string> SeperateLine(string line, string seperator) {
    vector<string> SVector;
    size_t pos;
    while ((pos = line.find(seperator)) != string::npos) {
        SVector.push_back(line.substr(0, pos));
        line.erase(0, pos + seperator.length());
    }
    SVector.push_back(line);
    return SVector;
}

SClient LinetoRecord(vector<string> SVector) {
    SClient client;
    client.AccountNumber = SVector[0];
    client.PassCode = SVector[1];
    client.AccoutName = SVector[2];
    client.AccountPhone = SVector[3];
    client.AccountBalance = stod(SVector[4]);
    return client;
}

vector<SClient> LoadClient(string Filename) {
    vector<SClient> Vclients;
    fstream file(Filename, ios::in);
    if (!file.is_open()) return Vclients;

    string line;
    while (getline(file, line)) {
        Vclients.push_back(LinetoRecord(SeperateLine(line, seperator)));
    }
    return Vclients;
}

string RecordToLine(SClient Client, string seperator) {
    string Line = "";
    Line += Client.AccountNumber + seperator;
    Line += Client.PassCode + seperator;
    Line += Client.AccoutName + seperator;
    Line += Client.AccountPhone + seperator;
    Line += to_string(Client.AccountBalance);
    return Line;
}

void NewClientToFile(string line) {
    fstream file;
    file.open(FileName, ios::out | ios::app);
    if (file.is_open()) {
        file << line << endl;
    }
    file.close();
    cout << "Account Added successfully";
}

SClient TakeclientInfo() {
    SClient NewClient;
    cout << "Enter Account Number: ";
    getline(cin >> ws, NewClient.AccountNumber);
    cout << "Enter PassCode: ";
    getline(cin, NewClient.PassCode);
    cout << "Enter your Name: ";
    getline(cin >> ws, NewClient.AccoutName);
    cout << "Enter your phone Number: ";
    getline(cin, NewClient.AccountPhone);
    cout << "Enter Account Balance: ";
    cin >> NewClient.AccountBalance;
    return NewClient;
}

void PrintClientRecord(SClient Client) {
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PassCode;
    cout << "| " << setw(40) << left << Client.AccoutName;
    cout << "| " << setw(12) << left << Client.AccountPhone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintAllClientsData(vector<SClient> vClients) {
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n_____________________________"
        "__________________________";
    cout << "___________________________"
        "______________\n"
        << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_____________________________"
        "__________________________";
    cout << "___________________________"
        "______________\n"
        << endl;
    for (SClient Client : vClients) {
        PrintClientRecord(Client);
        cout << endl;
    }
    cout << "\n_____________________________"
        "__________________________";
    cout << "___________________________"
        "______________\n"
        << endl;
}

void ShowClientList() {
    Header("Client List", 20);
    PrintAllClientsData(LoadClient(FileName));
    PressAnyKeyToMenu();
}

void AddNewClient() {
    Header("Add New Client", 20);
    NewClientToFile(RecordToLine(TakeclientInfo(), seperator));
    PressAnyKeyToMenu();
}

bool SearchClient() {
    string AccountNumber;
    SClient Clients;
    vector<SClient> ClientVector;

    cout << "Please enter account number: ";
    getline(cin >> ws, AccountNumber);

    ClientVector = LoadClient(FileName);
    for (SClient c : ClientVector) {
        if (c.AccountNumber == AccountNumber) {
            Clients = c;
            cout << "Account is Founded\n";
            PrintClientRecord(Clients);
            cout << '\n';
            return true;
        }
    }
    cout << "\nAccount doesn't exist\n";
    return false;
}

void DeleteClient() {
    vector <SClient> clients = LoadClient(FileName);
    char Ensure = 'y';
    Header("Delete Client", 20);
    if (SearchClient()) {
        PrintClientRecord(client);
        cout << "Are you sure you want to delte the Client? [Y/N}: ";
        cin >> Ensure;
        if (tolower(Ensure) == 'y') {
            client.DeleteFlag = true;
        }
        fstream File;
        File.open(FileName, ios::out);
        if (File.is_open()) {
            for (size_t i = 0; i < clients.size(); i++) {
                if (client.DeleteFlag == false) {
                    File << RecordToLine(client, seperator) << endl;
                }
            }
            File.close();
            cout << "Account deleted";
        }
    }
    else {
    }
    PressAnyKeyToMenu();
}

int FindClientIndexByAcc(const vector<SClient>& v, const string& acc);
void PressAnyKeyToMenu();

void UpdateClient() {
    Header("Update Client", 20);
    cout << "Enter account number to update: ";
    string acc;
    getline(cin >> ws, acc);
    vector<SClient> clients = LoadClient(FileName);
    int idx = FindClientIndexByAcc(clients, acc);
    if (idx < 0) {
        cout << "Account not found.\n";
        PressAnyKeyToMenu();
        return;
    }
    cout << "\nCurrent record:\n";
    PrintClientRecord(clients[idx]);
    cout << "\n\nEnter new values (leave blank to keep current):\n";
    string line;
    cout << "New PassCode [" << clients[idx].PassCode << "]: ";
    getline(cin, line);
    if (!line.empty()) clients[idx].PassCode = line;
    cout << "New Name [" << clients[idx].AccoutName << "]: ";
    getline(cin, line);
    if (!line.empty()) clients[idx].AccoutName = line;
    cout << "New Phone [" << clients[idx].AccountPhone << "]: ";
    getline(cin, line);
    if (!line.empty()) clients[idx].AccountPhone = line;
    cout << "New Balance [" << clients[idx].AccountBalance << "]: ";
    getline(cin, line);
    if (!line.empty()) clients[idx].AccountBalance = stod(line);
    fstream file(FileName, ios::out | ios::trunc);
    if (file.is_open()) {
        for (const auto& c : clients)
            file << RecordToLine(c, seperator) << '\n';
        file.close();
        cout << "\nUpdated record:\n";
        PrintClientRecord(clients[idx]);
        cout << '\n';
    }
    else {
        cout << "Failed to open file for writing.\n";
    }
    PressAnyKeyToMenu();
}

Page UserChoice() {
    short choice;
    cout << "Please select an option: ";
    cin >> choice;

    Page userChoice = Page(choice);

    switch (userChoice) {
    case ShowClient: system("cls"); ShowClientList(); break;
    case AddNew:     system("cls"); AddNewClient();   break;
    case Delete:     system("cls"); DeleteClient();   break;
    case Update:     system("cls"); UpdateClient();   break;
    case Exit:       cout << "Exiting...\n";          break;
    default:         cout << "Invalid choice!\n";     break;
    }
    return userChoice;
}

int FindClientIndexByAcc(const vector<SClient>& v, const string& acc) {
    for (size_t i = 0; i < v.size(); ++i)
        if (v[i].AccountNumber == acc) return static_cast<int>(i);
    return -1;
}



int main() {
    Page choice;
    do {
        MainMenu();
        choice = UserChoice();
    } while (choice != Exit);
}
