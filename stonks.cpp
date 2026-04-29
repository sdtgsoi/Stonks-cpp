#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

// this program is a c++ practice by rewriting a programming assignment
// previously written in Java
bool equalsIgnoreCase(const std::string& a, const std::string& b) {
    return a.size() == b.size() && 
           std::equal(a.begin(), a.end(), b.begin(), [](char char1, char char2) {
               return std::tolower(char1) == std::tolower(char2);
           });
}

void buyStock(int numStocks, string stocks[], double prices[], double portfolio[]) {
    cout << "Enter the stock ticker: ";
    string stockChosen, temp;
    cin >> stockChosen;
    cout << "Enter your buget: ";
    cin >> temp;
    double budget = stod(temp);
    bool flag = false;
    if (budget > 5.00) {
        for (int i=0; i < numStocks; i++) {
            if (equalsIgnoreCase(stocks[i], stockChosen)) {
                portfolio[i] += budget/prices[i];
                cout << "You successfully bought " << stockChosen << ".";
                flag = true;
            }
        }
    } else {
        cout << "Budget must be at least 5" << endl;
    }
    if (!flag) {
        cout << "Stock not found" << endl;
    }
}

void sellStock(int numStocks, string stocks[], double portfolio[]) {
    cout << "Enter the stock ticker: ";
    string stockChosen, temp;
    cin >> stockChosen;
    cout << "Enter the number of shares to sell: ";
    cin >> temp;
    double numShares = stod(temp);
    bool flag = false;
    for (int i=0; i<numStocks; i++) {
        if (equalsIgnoreCase(stocks[i], stockChosen)) {
            flag = true;
            if (numShares < portfolio[i]) {
                portfolio[i] -= numShares;
                cout << "You successfully sold " << numShares << " shares of " << stockChosen << ".\n";
            } else {
                cout << "You do not have enough shares of " << 
                    stockChosen << " to sell " << numShares << " shares.\n";
            }
            break;
        }
    }
    if (!flag) {
        cout << "stock not found" << endl;
    }
}

void display(int numStocks, string stocks[], double portfolio[]) {
    cout << "\nPortfolio:\n";
    for (int i=0; i<numStocks; i++) {
        if (portfolio[i] != 0) {
            cout << stocks[i] << " " << portfolio[i] << endl;
        }
    }
}

void loadFile(fstream& file, string stocks[], double prices[], int numStocks) {
    string line, word;
    getline(file, line);
    getline(file, line);
    for (int i=0; i<numStocks; i++) {
        getline(file, line);
        stringstream ss(line);
        ss >> word;
        stocks[i] = word;
        ss >> word;
        double price = stod(word);
        prices[i] = price;
    }
}

void saveToFile(int numStocks, string stocks[], double portfolio[]) {
    //input the file name
    cout << "Enter new portfolio file name: ";
    string fname;
    cin >> fname;
    fstream saveFile(fname);
    for (int i=0; i<numStocks; i++) {
        if (portfolio[i] != 0) {
            saveFile << stocks[i] << " " << portfolio[i];
        }
    }
    saveFile.close();
}



int main() {
    fstream file;
    string temp, choice="";
    cout << fixed << setprecision(3);
    file.open("./stonks.tsv", ios::in | ios::out);
    int numStocks;
    file >> temp;
    numStocks = stoi(temp);
    string stocks[numStocks];
    double prices[numStocks], portfolio[numStocks];
    loadFile(file, stocks, prices, numStocks);
    
    cout << "Welcome to the Stocks Simulator!\nThere are " << numStocks << "stocks on the market: " << endl;
    for (int i=0; i<numStocks; i++) {
        cout << stocks[i] << ": " << prices[i] << endl;
    }
    
    while (!equalsIgnoreCase(choice, "q")) {
        
        cout << "\nMenu: (B)uy, (Se)ll, (D)isplay, (S)ave, (Q)uit\nEnter your choice: ";
        cin >> choice;
        if (equalsIgnoreCase(choice, "B")) {
            buyStock(numStocks, stocks, prices, portfolio);
        } else if (equalsIgnoreCase(choice, "Se")) {
            sellStock(numStocks, stocks, portfolio);
        } else if (equalsIgnoreCase(choice, "D")) {
            display(numStocks, stocks, portfolio);
        } else if (equalsIgnoreCase(choice, "S")) { 
            saveToFile(numStocks, stocks, portfolio);
        }
    }
    file.close();
    return 0;
}
