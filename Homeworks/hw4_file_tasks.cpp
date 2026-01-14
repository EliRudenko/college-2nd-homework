#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

using namespace std;

// Задание 1: дописываем строки в файл
void Task1AppendLines() {
    ofstream file("task1_output.txt", ios::app);
    if (!file) {
        cout << "Cannot open file." << endl;
        return;
    }
    cout << "Enter lines (empty line to finish):" << endl;
    string line;
    getline(cin, line);
    while (!line.empty()) {
        file << line << "\n";
        getline(cin, line);
    }
}

// Задание 2: считаем строки и слова
void Task2CountLinesWords() {
    string fileName;
    cout << "File name: ";
    getline(cin, fileName);
    ifstream file(fileName.c_str());
    if (!file) {
        cout << "Cannot open file." << endl;
        return;
    }
    string line;
    int lines = 0;
    int words = 0;
    while (getline(file, line)) {
        lines++;
        stringstream ss(line);
        string word;
        while (ss >> word) {
            words++;
        }
    }
    cout << "Lines: " << lines << ", Words: " << words << endl;
}

// Задание 3: запись массива в бинарный файл и чтение
void Task3BinaryArray() {
    int n;
    cout << "Array size: ";
    cin >> n;
    vector<int> data(n);
    for (int i = 0; i < n; ++i) {
        cout << "Element " << i << ": ";
        cin >> data[i];
    }
    cin.ignore();

    ofstream out("array.bin", ios::binary);
    out.write((char*)&n, sizeof(n));
    out.write((char*)&data[0], sizeof(int) * n);
    out.close();

    ifstream in("array.bin", ios::binary);
    int size = 0;
    in.read((char*)&size, sizeof(size));
    vector<int> readData(size);
    in.read((char*)&readData[0], sizeof(int) * size);
    in.close();

    cout << "Read array: ";
    for (int i = 0; i < size; ++i) {
        cout << readData[i] << " ";
    }
    cout << endl;
}

// Задание 4: копия графического файла
void Task4CopyGraphic() {
    string src;
    string dst;
    cout << "Source file: ";
    getline(cin, src);
    cout << "Destination file: ";
    getline(cin, dst);

    ifstream in(src.c_str(), ios::binary);
    ofstream out(dst.c_str(), ios::binary);
    if (!in || !out) {
        cout << "Cannot open files." << endl;
        return;
    }
    out << in.rdbuf();
    cout << "Copied." << endl;
}

// Задание 5: поменять местами содержимое файлов
void Task5SwapFiles() {
    string file1;
    string file2;
    cout << "First file: ";
    getline(cin, file1);
    cout << "Second file: ";
    getline(cin, file2);

    ifstream in1(file1.c_str(), ios::binary);
    ifstream in2(file2.c_str(), ios::binary);
    if (!in1 || !in2) {
        cout << "Cannot open files." << endl;
        return;
    }
    string content1((istreambuf_iterator<char>(in1)), istreambuf_iterator<char>());
    string content2((istreambuf_iterator<char>(in2)), istreambuf_iterator<char>());
    in1.close();
    in2.close();

    ofstream out1(file1.c_str(), ios::binary);
    ofstream out2(file2.c_str(), ios::binary);
    out1 << content2;
    out2 << content1;
    cout << "Swapped." << endl;
}

// Задание 6: разбить файл на части и собрать обратно
void Task6SplitAndMerge() {
    string src;
    cout << "Source file: ";
    getline(cin, src);
    int partSize;
    cout << "Part size (bytes): ";
    cin >> partSize;
    cin.ignore();

    ifstream in(src.c_str(), ios::binary);
    if (!in) {
        cout << "Cannot open file." << endl;
        return;
    }
    vector<string> parts;
    int index = 1;
    while (true) {
        vector<char> buffer(partSize);
        in.read(&buffer[0], partSize);
        int readBytes = (int)in.gcount();
        if (readBytes <= 0) {
            break;
        }
        string partName = src + ".part" + to_string(index);
        ofstream out(partName.c_str(), ios::binary);
        out.write(&buffer[0], readBytes);
        parts.push_back(partName);
        index++;
    }
    in.close();

    string result;
    cout << "Result file: ";
    getline(cin, result);
    ofstream merged(result.c_str(), ios::binary);
    for (size_t i = 0; i < parts.size(); ++i) {
        ifstream part(parts[i].c_str(), ios::binary);
        merged << part.rdbuf();
    }
    cout << "Split and merged." << endl;
}

// Задание 7: удалить все строки с <img
void Task7RemoveImages() {
    string src;
    string dst;
    cout << "HTML source: ";
    getline(cin, src);
    cout << "Output file: ";
    getline(cin, dst);

    ifstream in(src.c_str());
    ofstream out(dst.c_str());
    if (!in || !out) {
        cout << "Cannot open files." << endl;
        return;
    }

    string line;
    while (getline(in, line)) {
        if (line.find("<img") != string::npos) {
            continue;
        }
        out << line << "\n";
    }
    cout << "Images removed." << endl;
}

// Упрощенная нормализация слова
string NormalizeWord(const string& word) {
    string result;
    for (size_t i = 0; i < word.size(); ++i) {
        char c = (char)tolower((unsigned char)word[i]);
        if (isalnum((unsigned char)c)) {
            result += c;
        }
    }
    return result;
}

// Задание 8: частота слов
void Task8WordFrequency() {
    string src;
    string dst;
    cout << "Source file: ";
    getline(cin, src);
    cout << "Output file: ";
    getline(cin, dst);

    ifstream in(src.c_str());
    if (!in) {
        cout << "Cannot open file." << endl;
        return;
    }

    struct WordCount {
        string word;
        int count;
    };

    vector<WordCount> words;
    string word;
    while (in >> word) {
        string clean = NormalizeWord(word);
        if (clean.empty()) {
            continue;
        }
        bool found = false;
        for (size_t i = 0; i < words.size(); ++i) {
            if (words[i].word == clean) {
                words[i].count++;
                found = true;
                break;
            }
        }
        if (!found) {
            WordCount wc;
            wc.word = clean;
            wc.count = 1;
            words.push_back(wc);
        }
    }

    // Простая сортировка по убыванию количества
    for (size_t i = 0; i < words.size(); ++i) {
        for (size_t j = i + 1; j < words.size(); ++j) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    ofstream out(dst.c_str());
    for (size_t i = 0; i < words.size(); ++i) {
        out << words[i].word << " " << words[i].count << "\n";
    }
    cout << "Frequency saved." << endl;
}

int main() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n1 - Append lines to file\n2 - Count lines and words\n3 - Binary array\n";
        cout << "4 - Copy graphic file\n5 - Swap files\n6 - Split and merge file\n";
        cout << "7 - Remove images from HTML\n8 - Word frequency\n0 - Exit\n";
        cout << "Choose: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                Task1AppendLines();
                break;
            case 2:
                Task2CountLinesWords();
                break;
            case 3:
                Task3BinaryArray();
                break;
            case 4:
                Task4CopyGraphic();
                break;
            case 5:
                Task5SwapFiles();
                break;
            case 6:
                Task6SplitAndMerge();
                break;
            case 7:
                Task7RemoveImages();
                break;
            case 8:
                Task8WordFrequency();
                break;
            case 0:
                break;
            default:
                cout << "Unknown option." << endl;
                break;
        }
    }
    return 0;
}
