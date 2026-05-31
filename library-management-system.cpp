#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

class Book
{
public:
    int bookId;
    string title;
    string author;
    string status;
};

void addBook()
{
    Book b;

    cout << "\nEnter Book ID: ";
    cin >> b.bookId;
    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, b.title);

    cout << "Enter Author Name: ";
    getline(cin, b.author);

    b.status = "Available";

    ofstream file("books.txt", ios::app);

    file << b.bookId << "|"
         << b.title << "|"
         << b.author << "|"
         << b.status << endl;

    file.close();

    cout << "\nBook Added Successfully!\n";
}

void displayBooks()
{
    ifstream file("books.txt");

    string line;

    cout << "\n      BOOK RECORDS      \n\n";

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

void searchByTitle()
{
    string searchTitle;

    cout << "\nEnter Book Title: ";
    cin.ignore();
    getline(cin, searchTitle);

    ifstream file("books.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        string temp = "";
        string data[4];
        int index = 0;

        for (char ch : line)
        {
            if (ch == '|')
            {
                data[index] = temp;
                index++;
                temp = "";
            }
            else
            {
                temp += ch;
            }
        }

        data[index] = temp;

        if (data[1] == searchTitle)
        {
            cout << "\nBook Found\n";
            cout << "Book ID : " << data[0] << endl;
            cout << "Title   : " << data[1] << endl;
            cout << "Author  : " << data[2] << endl;
            cout << "Status  : " << data[3] << endl;

            found = true;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nBook Not Found!\n";
    }
}

void searchByAuthor()
{
    string searchAuthor;

    cout << "\nEnter Author Name: ";
    cin.ignore();
    getline(cin, searchAuthor);

    ifstream file("books.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        string temp = "";
        string data[4];
        int index = 0;

        for (char ch : line)
        {
            if (ch == '|')
            {
                data[index] = temp;
                index++;
                temp = "";
            }
            else
            {
                temp += ch;
            }
        }

        data[index] = temp;

        if (data[2] == searchAuthor)
        {
            cout << "\nBook Found\n";
            cout << "Book ID : " << data[0] << endl;
            cout << "Title   : " << data[1] << endl;
            cout << "Author  : " << data[2] << endl;
            cout << "Status  : " << data[3] << endl;

            found = true;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nNo Books Found For This Author!\n";
    }
}

void issueBook()
{
    int bookId;

    cout << "\nEnter Book ID to Issue: ";
    cin >> bookId;

    ifstream file("books.txt");

    vector<string> records;
    string line;
    bool found = false;

    while (getline(file, line))
    {
        string temp = "";
        string data[4];
        int index = 0;

        for (char ch : line)
        {
            if (ch == '|')
            {
                data[index] = temp;
                index++;
                temp = "";
            }
            else
            {
                temp += ch;
            }
        }

        data[index] = temp;

        if (stoi(data[0]) == bookId)
        {
            found = true;

            if (data[3] == "Issued")
            {
                cout << "\nBook Already Issued!\n";
                records.push_back(line);
            }
            else
            {
                string newRecord =
                    data[0] + "|" +
                    data[1] + "|" +
                    data[2] + "|" +
                    "Issued";

                records.push_back(newRecord);

                cout << "\nBook Issued Successfully!\n";
            }
        }
        else
        {
            records.push_back(line);
        }
    }

    file.close();

    ofstream outFile("books.txt");

    for (int i = 0; i < records.size(); i++)
    {
        outFile << records[i] << endl;
    }

    outFile.close();

    if (!found)
    {
        cout << "\nBook Not Found!\n";
    }
}

void returnBook()
{
    int bookId;

    cout << "\nEnter Book ID to Return: ";
    cin >> bookId;

    ifstream file("books.txt");

    vector<string> records;
    string line;
    bool found = false;

    while (getline(file, line))
    {
        string temp = "";
        string data[4];
        int index = 0;

        for (char ch : line)
        {
            if (ch == '|')
            {
                data[index] = temp;
                index++;
                temp = "";
            }
            else
            {
                temp += ch;
            }
        }

        data[index] = temp;

        if (stoi(data[0]) == bookId)
        {
            found = true;

            string newRecord =
                data[0] + "|" +
                data[1] + "|" +
                data[2] + "|" +
                "Available";

            records.push_back(newRecord);

            cout << "\nBook Returned Successfully!\n";
        }
        else
        {
            records.push_back(line);
        }
    }

    file.close();

    ofstream outFile("books.txt");

    for (int i = 0; i < records.size(); i++)
    {
        outFile << records[i] << endl;
    }

    outFile.close();

    if (!found)
    {
        cout << "\nBook Not Found!\n";
    }
}

void deleteBook()
{
    int bookId;

    cout << "\nEnter Book ID to Delete: ";
    cin >> bookId;

    ifstream file("books.txt");

    vector<string> records;
    string line;
    bool found = false;

    while (getline(file, line))
    {
        string temp = "";
        string data[4];
        int index = 0;

        for (char ch : line)
        {
            if (ch == '|')
            {
                data[index] = temp;
                index++;
                temp = "";
            }
            else
            {
                temp += ch;
            }
        }

        data[index] = temp;

        if (stoi(data[0]) == bookId)
        {
            found = true;
        }
        else
        {
            records.push_back(line);
        }
    }

    file.close();

    ofstream outFile("books.txt");

    for (int i = 0; i < records.size(); i++)
    {
        outFile << records[i] << endl;
    }

    outFile.close();

    if (found)
    {
        cout << "\nBook Deleted Successfully!\n";
    }
    else
    {
        cout << "\nBook Not Found!\n";
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\nLIBRARY MANAGEMENT SYSTEM\n\n";

        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search By Title\n";
        cout << "4. Search By Author\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Delete Book\n";
        cout << "8. Exit\n\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchByTitle();
            break;

        case 4:
            searchByAuthor();
            break;

        case 5:
            issueBook();
            break;

        case 6:
            returnBook();
            break;

        case 7:
            deleteBook();
            break;

        case 8:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}