#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cctype>
#include <cstdlib>
using namespace std;
void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();          

    system("cls");      
}
void notepadCreateFile() {
    string fileName, content;
    cout << "\n[Create File]\nEnter file name (e.g., doc.txt): ";
    cin >> fileName;
    clearInputBuffer();
    ofstream fout(fileName, ios::out | ios::trunc);
    if (!fout.is_open()) {
        cout << "Error: Could not create/open file!\n";
        return;

    }
    cout << "Enter text to write (type END on a new line to stop):\n";
    while (true) {
        getline(cin, content);
        if (content == "END") break;
        fout << content << "\n";
    }
    fout.close();
    cout << "File created and saved successfully!\n";
}
void notepadReadFile() {
    string fileName, line;
    cout << "\n[Read File]\nEnter file name to open: ";
    cin >> fileName;
    ifstream fin(fileName);
    if (!fin.is_open()) {
        cout << "Error: File does not exist or could not be opened!\n";
        return;
    }
    cout << "\n--- File Contents (" << fileName << ") ---\n";
    int lineNumber = 1;
    while (getline(fin, line)) {
        cout << lineNumber++ << ": " << line << "\n";
    }
    cout << "-------------------------------------\n";
    fin.close();
}
void notepadAppendFile() {
    string fileName, content;
    cout << "\n[Append File]\nEnter file name: ";
    cin >> fileName;
    clearInputBuffer();
    ofstream fout(fileName, ios::out | ios::app);
    if (!fout.is_open()) {
        cout << "Error: File could not be opened!\n";
        return;
    }
    cout << "Enter text to append (type END on a new line to stop):\n";
    while (true) {

        getline(cin, content);
        if (content == "END") break;
        fout << content << "\n";
    }
    fout.close();
    cout << "Text appended successfully!\n";
}
void notepadSeekWrite() {
    string fileName, newText;
    long long offset;
    cout << "\n[Modify at Byte Position (seekp)]\nEnter file name: ";
    cin >> fileName;
    cout << "Enter byte offset to start writing from: ";
    cin >> offset;
    clearInputBuffer();
    fstream file(fileName, ios::in | ios::out);
    if (!file.is_open()) {
        cout << "Error: File does not exist or could not be opened!\n";
        return;
    }
    file.seekp(offset, ios::beg);
    cout << "Current write pointer position (tellp): " << file.tellp() << "\n";
    cout << "Enter text to write over existing content: ";
    getline(cin, newText);
    file << newText;
    file.close();
    cout << "File content modified successfully!\n";
}
void notepadFileStats() {
    string fileName;
    cout << "\n[File Details & Size]\nEnter file name: ";
    cin >> fileName;
    ifstream fin(fileName, ios::binary); 
    if (!fin.is_open()) {
        cout << "Error: File could not be opened!\n";
        return;

    }
    fin.seekg(0, ios::end);
    streampos fileSize = fin.tellg();
    fin.seekg(0, ios::beg); 
    string line;
    int lineCount = 0;
    while (getline(fin, line)) {
        lineCount++;
    }
    cout << "\n--- File Statistics ---\n";
    cout << "File Name: " << fileName << "\n";
    cout << "Total Size: " << fileSize << " bytes\n";
    cout << "Total Lines: " << lineCount << "\n";
    cout << "-----------------------\n";
    fin.close();
}
string applyCaesarCipher(const string& text, int shift) {
    string result = "";
    shift = (shift % 26 + 26) % 26;
    for (char c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            result += static_cast<char>(base + (c - base + shift) % 26);
        } else {
            result += c;
        }
    }
    return result;
}
void notepadEncryptFile() {
    string fileName;
    int key;
    cout << "\n[Encrypt File]\nEnter file name to encrypt: ";
    cin >> fileName;
    cout << "Enter encryption key (integer shift): ";
    cin >> key;

    ifstream fin(fileName);
    if (!fin.is_open()) {
        cout << "Error: File could not be opened!\n";
        return;
    }
    string encryptedContent = "";
    string line;
    while (getline(fin, line)) {
        encryptedContent += applyCaesarCipher(line, key) + "\n";
    }
    fin.close();
    ofstream fout(fileName, ios::out | ios::trunc);
    fout << encryptedContent;
    fout.close();
    cout << "File '" << fileName << "' encrypted successfully!\n";
}
void notepadDecryptFile() {
    string fileName;
    int key;
    cout << "\n[Decrypt File]\nEnter file name to decrypt: ";
    cin >> fileName;
    cout << "Enter decryption key (integer shift): ";
    cin >> key;
    ifstream fin(fileName);
    if (!fin.is_open()) {
        cout << "Error: File could not be opened!\n";
        return;
    }
    string decryptedContent = "";
    string line;
    while (getline(fin, line)) {
        decryptedContent += applyCaesarCipher(line, -key) + "\n";
    }
    fin.close();
    ofstream fout(fileName, ios::out | ios::trunc);
    fout << decryptedContent;

    fout.close();
    cout << "File '" << fileName << "' decrypted successfully!\n";
}
void countWords()
{
    string fileName, word;

    cout << "\n[Count Total Words]\n";
    cout << "Enter file name: ";
    cin >> fileName;

    ifstream fin(fileName);

    if (!fin.is_open())
    {
        cout << "Error: File could not be opened!\n";
        return;
    }

    int wordCount = 0;

    while (fin >> word)
    {
        wordCount++;
    }

    fin.close();

    cout << "\nTotal Words: " << wordCount << endl;
}
void notePad() {
    int choice = 0;
    do {
        cout << "\n====================================\n";
        cout << " CONSOLE NOTEPAD UTILITY \n";
        cout << "====================================\n";
        cout << "1. Create New File (New / Clear)\n";
        cout << "2. Open and Read File (Open)\n";
        cout << "3. Append Text (Save / Add)\n";
        cout << "4. Modify Text at Position (seekp)\n";
        cout << "5. View File Stats (tellg / seekg)\n";
        cout << "6. Encrypt File (Caesar Cipher)\n";
        cout << "7. Decrypt File (Caesar Cipher)\n";
        cout << "8. Count Total Words\n";
        cout << "9. Exit Notepad\n";
        cout << "------------------------------------\n";
        cout << "Enter your choice (1-9): ";
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            clearInputBuffer();
            continue;
        }
        switch(choice)
        {
            case 1:
            notepadCreateFile();
            pauseScreen();
            break;

            case 2:
            notepadReadFile();
            pauseScreen();
            break;

            case 3:
            notepadAppendFile();
            pauseScreen();
            break;

            case 4:
            notepadSeekWrite();
            pauseScreen();
            break;

            case 5:
            notepadFileStats();
            pauseScreen();
            break;

            case 6:
            notepadEncryptFile();
            pauseScreen();
            break;

            case 7:
            notepadDecryptFile();
            pauseScreen();
            break;

            case 8:
            countWords();
            pauseScreen();
            break;

            case 9:
            cout << "\nExiting Console Notepad. Goodbye!\n";
            break;

            default:
            cout << "Invalid option! Choose between 1 and 9.\n";
        }
    } while (choice != 9);
}
int main() {
    notePad();
    return 0;
}