#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <map>
#include <algorithm>
#include <stack>
#include <ctime>

using namespace std;


string removeVietnameseAccent(string s) {
    vector<pair<string, string>> accents = {
        {"á","a"},{"à","a"},{"ả","a"},{"ã","a"},{"ạ","a"},{"â","a"},{"ấ","a"},{"ầ","a"},{"ẩ","a"},{"ẫ","a"},{"ậ","a"},{"ă","a"},{"ắ","a"},{"ằ","a"},{"ẳ","a"},{"ẵ","a"},{"ặ","a"},
        {"é","e"},{"è","e"},{"ẻ","e"},{"ẽ","e"},{"ẹ","e"},{"ê","e"},{"ế","e"},{"ề","e"},{"ể","e"},{"ễ","e"},{"ệ","e"},
        {"í","i"},{"ì","i"},{"ỉ","i"},{"ĩ","i"},{"ị","i"},
        {"ó","o"},{"ò","o"},{"ỏ","o"},{"õ","o"},{"ọ","o"},{"ô","o"},{"ố","o"},{"ồ","o"},{"ổ","o"},{"ỗ","o"},{"ộ","o"},{"ơ","o"},{"ớ","o"},{"ờ","o"},{"ở","o"},{"ỡ","o"},{"ợ","o"},
        {"ú","u"},{"ù","u"},{"ủ","u"},{"ũ","u"},{"ụ","u"},{"ư","u"},{"ứ","u"},{"ừ","u"},{"ử","u"},{"ữ","u"},{"ự","u"},
        {"ý","y"},{"ỳ","y"},{"ỷ","y"},{"ỹ","y"},{"ỵ","y"},{"đ","d"},
        {"Á","a"},{"À","a"},{"Â","a"},{"Ă","a"},{"É","e"},{"Ê","e"},{"Í","i"},{"Ó","o"},{"Ô","o"},{"Ơ","o"},{"Ú","u"},{"Ư","u"},{"Ý","y"},{"Đ","d"}
    };
    for (auto& a : accents) {
        size_t pos;
        while ((pos = s.find(a.first)) != string::npos) {
            s.replace(pos, a.first.length(), a.second);
        }
    }
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

// 2. CẤU TRÚC DỮ LIỆU
struct Contact {
    string name;
    string name_no_accent;
    vector<string> phones;
    string email;
    set<string> tags;
    time_t lastContacted = 0;
    int callCount = 0;
};

enum class ActionType { ADD, DELETE };
struct Action {
    ActionType type;
    Contact data;
};

//global
vector<Contact> contacts;
stack<Action> history;

// 3. CÁC HÀM CHỨC NĂNG
void addContact(const Contact& c) {
    contacts.push_back(c);
    history.push({ActionType::ADD, c});
}

void deleteContact(const string& name) {
    auto it = find_if(contacts.begin(), contacts.end(),
        [&](const Contact& c) { return c.name == name; });

    if (it != contacts.end()) {
        history.push({ActionType::DELETE, *it}); 
        contacts.erase(it);
        cout << "Da xoa lien he.\n";
    } else {
        cout << "Khong tim thay ten de xoa.\n";
    }
}

void makeCall(const string& name) {
    auto it = find_if(contacts.begin(), contacts.end(),
        [&](const Contact& c) { return c.name == name; });

    if (it != contacts.end()) {
        it->callCount++;
        it->lastContacted = time(nullptr);
        cout << "Dang goi cho " << it->name << "... (Tong luot goi: " << it->callCount << ")\n";
    } else {
        cout << "Khong tim thay ten trong danh ba.\n";
    }
}

void undo() {
    if (history.empty()) {
        cout << "Khong co hanh dong nao de hoan tac!\n";
        return;
    }
    Action last = history.top();
    history.pop();

    if (last.type == ActionType::ADD) {
        auto it = find_if(contacts.begin(), contacts.end(),
            [&](const Contact& c) { return c.name == last.data.name; });
        if (it != contacts.end()) contacts.erase(it);
    } else {
        contacts.push_back(last.data);
    }
}

// 4. TÌM KIẾM VÀ THỐNG KÊ
vector<Contact> searchByName(const string& key) {
    vector<Contact> result;
    string key_no_accent = removeVietnameseAccent(key);
    copy_if(contacts.begin(), contacts.end(), back_inserter(result),
        [&](const Contact& c) {
            return c.name_no_accent.find(key_no_accent) != string::npos;
        });
    return result;
}

void sortByRecentContact() {
    sort(contacts.begin(), contacts.end(),
        [](const Contact& a, const Contact& b) { return a.lastContacted > b.lastContacted; });
}

map<string, int> statisticsByTag() {
    map<string, int> stat;
    for (const auto& c : contacts)
        for (const auto& tag : c.tags) stat[tag]++;
    return stat;
}

vector<Contact> topCalled(int k = 3) {
    vector<Contact> temp = contacts;
    int actual_k = min(k, (int)temp.size());
    if (actual_k == 0) return {};
    partial_sort(temp.begin(), temp.begin() + actual_k, temp.end(),
        [](const Contact& a, const Contact& b) { return a.callCount > b.callCount; });
    temp.resize(actual_k);
    return temp;
}

// 5. GIAO DIỆN
void showContact(const Contact& c) {
    cout << "Ten: " << c.name << " | Email: " << c.email << endl;
    cout << "So dien thoai: ";
    for (const auto& p : c.phones) cout << p << " ";
    cout << "\nTag: ";
    for (const auto& t : c.tags) cout << t << " ";
    cout << "\nSo lan goi: " << c.callCount << endl;
}

Contact inputContact() {
    Contact c;
    cout << "Nhap ten: "; getline(cin, c.name);
    c.name_no_accent = removeVietnameseAccent(c.name);
    cout << "Nhap email: "; getline(cin, c.email);
    cout << "Nhap so dien thoai (nhap 0 de dung): ";
    while (true) {
        string p; getline(cin, p);
        if (p == "0") break;
        c.phones.push_back(p);
    }
    cout << "Nhap tag (nhap 0 de dung): ";
    while (true) {
        string t; getline(cin, t);
        if (t == "0") break;
        c.tags.insert(t);
    }
    return c;
}

void menu() {
    cout << "\n===== QUAN LY DANH BA =====\n";
    cout << "1. Them lien he\n";
    cout << "2. Xoa lien he theo ten\n";
    cout << "3. Tim kiem theo ten\n";
    cout << "4. Sap xep theo lan lien he gan nhat\n";
    cout << "5. Top lien he goi nhieu nhat\n";
    cout << "6. Thong ke theo tag\n";
    cout << "7. Goi dien (Thuc hien cuoc goi)\n";
    cout << "8. Undo\n";
    cout << "0. Thoat\n";
    cout << "Chon: ";
}

int main() {
    while (true) {
        menu();
        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore();

        if (choice == 0) break;
        else if (choice == 1) addContact(inputContact());
        else if (choice == 2) {
            string name; cout << "Nhap ten can xoa: "; getline(cin, name);
            deleteContact(name);
        }
        else if (choice == 3) {
            string key; cout << "Nhap tu khoa: "; getline(cin, key);
            auto result = searchByName(key);
            if (result.empty()) cout << "Khong tim thay.\n";
            else {
                for (const auto& c : result) {
                    showContact(c);
                    cout << "------------------\n";
                }
            }
        }
        else if (choice == 4) { sortByRecentContact(); cout << "Da sap xep.\n"; }
        else if (choice == 5) {
            for (const auto& c : topCalled()) {
                showContact(c);
                cout << "------------------\n";
            }
        }
        else if (choice == 6) {
            for (const auto& [tag, count] : statisticsByTag())
                cout << tag << ": " << count << " nguoi\n";
        }
        else if (choice == 7) {
            string name; cout << "Nhap ten nguoi muon goi: "; getline(cin, name);
            makeCall(name);
        }
        else if (choice == 8) {
            undo();
            cout << "Da thuc hien Undo.\n";
        }
    }
    return 0;
}
