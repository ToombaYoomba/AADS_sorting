#include <iostream>
#include <string>
#include <codecvt>
#include <locale>
#include <vector>
#include <fstream>
#include <random>
#include <algorithm>
using namespace std;

void printVector(vector<string> vect){
    for (string str : vect) {
        cout << str << endl;
    }
}

void printTable(vector<string> keys, vector<string> data){
    for (size_t i=0; i < keys.size(); i++){
        cout << keys[i] << "    |    " << data[i] << endl;
    }
}

vector<string> importKeys(string file_path="./keys.txt"){
    vector<string> keys;
    ifstream file(file_path);
    string line;
    while (getline(file, line)) {
        // cout << line << endl;
        keys.push_back(line);
    }
    return keys;
}

vector<string> importData(string file_path="./data.txt"){
    vector<string> data;
    ifstream file(file_path);
    string line;
    while (getline(file, line)) {
        // cout << line << endl;
        data.push_back(line);
    }
    return data;
}

pair<vector<string>, vector<string>> generateRandomSorted(vector<string> keys, vector<string> data, int num=5){
    vector<string> keysSorted;
    srand(time(0));
    size_t length = keys.size();
    int start = rand()%(length-num);
    // cout << start << endl;

    vector<string>::iterator start_it;
    vector<string>::iterator end_it;

    start_it = keys.begin() + start;
    end_it = keys.begin() + start + num;
    vector<string> subkey(start_it, end_it);
    

    start_it = data.begin() + start;
    end_it = data.begin() + start + num;
    vector<string> subdata(start_it, end_it);

    return {subkey, subdata};
}

pair<vector<string>, vector<string>> generateRandomReversed(vector<string> keys, vector<string> data, int num=5){
    auto [subkey, subdata] = generateRandomSorted(keys, data);
    vector<string> subkey_reverse = subkey;
    reverse(subkey_reverse.begin(), subkey_reverse.end());

    vector<string> subdata_reverse = subdata;
    reverse(subdata_reverse.begin(), subdata_reverse.end());

    return {subkey_reverse, subdata_reverse};
}

pair<vector<string>, vector<string>> generateRandom(vector<string> keys, vector<string> data, int num=5){
    vector<int> numbers(keys.size());
    iota(begin(numbers), end(numbers), 0);
    random_device rd;
    mt19937 g(rd());
    shuffle(numbers.begin(), numbers.end(), g);
    vector<int> subnumbers(numbers.begin(), numbers.begin() + num);
    // cout << "SUBNUMBERS" << endl;
    // for (int str : subnumbers) {
    //     cout << str << endl;
    // }

    vector<string> keysUnsorted;
    for (int i=0; i < subnumbers.size(); i++){
        keysUnsorted.push_back(keys[subnumbers[i]]);
    }

    vector<string> dataUnsorted;
    for (int i=0; i < subnumbers.size(); i++){
        dataUnsorted.push_back(data[subnumbers[i]]);
    }
    return {keysUnsorted, dataUnsorted};
}

long long convertUnicode(string s){
    long long sum = 0;
    wstring_convert<codecvt_utf8<wchar_t>, wchar_t> converter;
    wstring wide_s = converter.from_bytes(s);

    for (char32_t c : wide_s) {
        sum += static_cast<long long>(c);
    }

    return sum;
}

pair<vector<string>, vector<string>> insertionSort(vector<string> keys, vector<string> data){
    vector<string> sortedKeys = keys;
    vector<string> sortedData = data;
    size_t n = keys.size();
    int i, j;
    string key, key_data;
    int keyValue, currValue;

    for (i = 1; i < n; i++) {
        key = sortedKeys[i];
        key_data = sortedData[i];
        keyValue = convertUnicode(key);
        j = i - 1;

        while (j >= 0 && convertUnicode(sortedKeys[j]) > keyValue) {
            sortedKeys[j + 1] = sortedKeys[j];
            sortedData[j + 1] = sortedData[j];
            j = j - 1;
        }
        sortedKeys[j + 1] = key;
        sortedData[j + 1] = key_data;
    }

    return {sortedKeys, sortedData};
}

int main(){
    // cout << "START" << endl;
    // vector<string> keys = importKeys();
    // cout << "START" << endl;
    // vector<string> data = importData();

    // cout << "START X222222" << endl;
    // auto [subkey, subdata] = generateRandomSorted(keys, data);
    // printVector(subkey);
    // printVector(subdata);

    // cout << "START REVERSED" << endl;
    // auto [subkey_reverse, subdata_reverse] = generateRandomReversed(keys, data);
    // printVector(subkey_reverse);
    // printVector(subdata_reverse);

    // cout << "START random" << endl;
    // auto [subkey_random, subdata_random] = generateRandom(keys, data);
    // printVector(subkey_random);
    // cout << subdata_random.size() << endl;
    // printVector(subdata_random);

    // cout << "START SORTED" << endl;
    // // cout << convertUnicode("нежный") << endl;
    // // cout << convertUnicode("чудное") << endl;
    // auto [subkey_sorted, subdata_sorted] = insertionSort(subkey_random, subdata_random);
    // printVector(subkey_sorted);
    // printVector(subdata_sorted);

    string mini_div = "----------------------------------------";
    string div = "========================================";

    cout << "========The tree of life protocol========" << endl;
    cout << "import" << endl;
    cout << "sorted <num>" << endl;
    cout << "reversed <num>" << endl;
    cout << "random <num>" << endl;
    cout << "exit" << endl;

    vector<string> keys = importKeys();
    vector<string> data = importData();
    string command;
    

    while (true){
        cout << div << endl;
        cin >> command;

        if (command == "import"){
            keys = importKeys();
            data = importData();
            printTable(keys, data);
        }
        else if (command == "sorted"){
            int num;
            cin >> num;
            if (cin.fail()) {
                cout << "Please enter number" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            auto [subkey, subdata] = generateRandomSorted(keys, data, num);
            printTable(subkey, subdata);
            cout << mini_div << endl;
            auto [subkey_sorted, subdata_sorted] = insertionSort(subkey, subdata);
            printTable(subkey_sorted, subdata_sorted);
            
        }
        else if (command == "reversed"){
            int num;
            cin >> num;
            if (cin.fail()) {
                cout << "Please enter number" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            auto [subkey, subdata] = generateRandomReversed(keys, data, num);
            printTable(subkey, subdata);
            cout << mini_div << endl;
            auto [subkey_sorted, subdata_sorted] = insertionSort(subkey, subdata);
            printTable(subkey_sorted, subdata_sorted);
        }
        else if (command == "random"){
            int num;
            cin >> num;
            if (cin.fail()) {
                cout << "Please enter number" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            auto [subkey, subdata] = generateRandom(keys, data, num);
            printTable(subkey, subdata);
            cout << mini_div << endl;
            auto [subkey_sorted, subdata_sorted] = insertionSort(subkey, subdata);
            printTable(subkey_sorted, subdata_sorted);
        }
        else if (command == "exit"){
            break;
        }
        else{
            cout << "Unknown command" << endl;
        }
    }

    return 0;
}