#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

struct Tolov {
    string nomi;
    long long summa;
    bool tolangan;
};

// Kiritish oqimi tugaganda (EOF) dasturdan toza chiqish uchun maxsus belgi
struct EofChiqish {};

// Satr boshidagi va oxiridagi bo'sh joylarni olib tashlash
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Satr o'qish (getline false qaytarsa dasturni tugatish)
string satrOqi(const string& matn = "") {
    if (!matn.empty()) cout << matn;
    string s;
    if (!getline(cin, s)) {
        throw EofChiqish{};
    }
    return trim(s);
}

// Butun son o'qish va tekshirish
long long sonOqi(const string& matn = "") {
    string s = satrOqi(matn);
    if (s.empty()) {
        throw runtime_error("Son kiriting!");
    }
    try {
        size_t pos = 0;
        long long qiymat = stoll(s, &pos);
        if (pos != s.size()) {
            throw runtime_error("Son kiriting!");
        }
        return qiymat;
    } catch (const invalid_argument&) {
        throw runtime_error("Son kiriting!");
    } catch (const out_of_range&) {
        throw runtime_error("Son kiriting!");
    }
}

// Oraliqdagi sonni o'qish (A dan B gacha)
long long oraliqSonOqi(long long a, long long b, const string& matn = "") {
    long long qiymat = sonOqi(matn);
    if (qiymat < a || qiymat > b) {
        throw runtime_error("Son " + to_string(a) + " dan " + to_string(b) + " gacha bo'lishi kerak!");
    }
    return qiymat;
}

// 1. Yangi to'lov qo'shish
void qosh(vector<Tolov>& tolovlar) {
    string nomi = satrOqi("To'lov nomi: ");
    if (nomi.empty()) {
        throw runtime_error("To'lov nomi bo'sh bo'lmasligi kerak!");
    }

    long long summa = sonOqi("Summa (so'm): ");
    if (summa <= 0) {
        throw runtime_error("Summa musbat bo'lishi kerak!");
    }

    tolovlar.push_back({nomi, summa, false});
    cout << "To'lov qo'shildi (raqami: " << tolovlar.size() << ")." << endl;
}

// 2. Barcha to'lovlar ro'yxatini chiqarish
void royxat(const vector<Tolov>& tolovlar) {
    if (tolovlar.empty()) {
        cout << "To'lovlar yo'q" << endl;
        return;
    }

    for (size_t i = 0; i < tolovlar.size(); i++) {
        cout << i + 1 << ". " << tolovlar[i].nomi << " - "
             << tolovlar[i].summa << " so'm "
             << (tolovlar[i].tolangan ? "[TO'LANGAN]" : "[KUTILMOQDA]") << endl;
    }
}

// 3. To'lovni to'langan deb belgilash
void belgilash(vector<Tolov>& tolovlar) {
    long long raqam = sonOqi("To'lov raqami: ");

    if (raqam < 1 || raqam > static_cast<long long>(tolovlar.size())) {
        throw runtime_error("Bunday to'lov raqami yo'q!");
    }

    size_t indeks = static_cast<size_t>(raqam - 1);
    if (tolovlar[indeks].tolangan) {
        throw runtime_error("Bu to'lov allaqachon to'langan!");
    }

    tolovlar[indeks].tolangan = true;
    cout << "To'langan deb belgilandi." << endl;
}

// 4. To'langan va qarz summalarini hisoblash
void hisobot(const vector<Tolov>& tolovlar) {
    long long tolangan = 0;
    long long qarz = 0;

    for (const auto& t : tolovlar) {
        if (t.tolangan) {
            tolangan += t.summa;
        } else {
            qarz += t.summa;
        }
    }

    cout << "To'langan: " << tolangan << " so'm" << endl;
    cout << "Qarz (kutilmoqda): " << qarz << " so'm" << endl;
}

void menyuKorsat() {
    cout << "\n1. Qo'shish | 2. Ro'yxat | 3. To'landi deb belgilash | 4. Hisobot | 0. Chiqish\n";
}

int main() {
    vector<Tolov> tolovlar;

    while (true) {
        menyuKorsat();
        try {
            long long tanlov = oraliqSonOqi(0, 4, "Tanlov: ");

            if (tanlov == 0) {
                break;
            } else if (tanlov == 1) {
                qosh(tolovlar);
            } else if (tanlov == 2) {
                royxat(tolovlar);
            } else if (tanlov == 3) {
                belgilash(tolovlar);
            } else if (tanlov == 4) {
                hisobot(tolovlar);
            }
        } catch (const EofChiqish&) {
            break;
        } catch (const exception& e) {
            cout << "Xato: " << e.what() << endl;
        }
    }

    return 0;
}