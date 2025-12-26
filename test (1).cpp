#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <windows.h>
using namespace std;

const string DOSYA_ADI = "gorevler.txt";

void SetColor(int color) {
    static HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void gorevleriYukle(vector<string> &gorevler) {
    ifstream dosya(DOSYA_ADI);
    string satir;
    while (getline(dosya, satir)) {
        if (!satir.empty())
            gorevler.push_back(satir);
    }
    dosya.close();
}

void gorevleriKaydet(const vector<string> &gorevler) {
    ofstream dosya(DOSYA_ADI);
    for (auto &g : gorevler) {
        dosya << g << endl;
    }
    dosya.close();
}

void menu() {
    SetColor(11); // Cyan
    cout << "=====================================\n";
    SetColor(14); // Yellow
    cout << "         📋 Yapılacaklar Listesi      \n";
    SetColor(11); // Cyan
    cout << "=====================================\n";
    SetColor(10); // Green
    cout << "1. Görev Ekle\n";
    cout << "2. Görevleri Listele\n";
    SetColor(12); // Red
    cout << "3. Görev Sil\n";
    SetColor(13); // Magenta
    cout << "4. Çıkış\n";
    SetColor(15); // Beyaz (varsayılan)
    cout << "Seçiminiz: ";
}

int main() {
    vector<string> gorevler;
    int secim;

    gorevleriYukle(gorevler);

    while (true) {
        menu();
        cin >> secim;
        cin.ignore();

        if (secim == 1) {
            string gorev;
            SetColor(10); // Green
            cout << "Yeni görev: ";
            SetColor(15);
            getline(cin, gorev);
            gorevler.push_back(gorev);
            gorevleriKaydet(gorevler);
            SetColor(10);
            cout << "✅ Görev eklendi ve kaydedildi.\n";
            SetColor(15);
        }
        else if (secim == 2) {
            SetColor(11);
            cout << "\n--- Görevler ---\n";
            SetColor(15);
            if (gorevler.empty()) {
                SetColor(14);
                cout << "📭 Hiç görev yok.\n";
                SetColor(15);
            } else {
                for (size_t i = 0; i < gorevler.size(); i++) {
                    SetColor(14);
                    cout << i+1 << ". ";
                    SetColor(15);
                    cout << gorevler[i] << "\n";
                }
            }
        }
        else if (secim == 3) {
            int no;
            SetColor(12);
            cout << "Silmek istediğiniz görev numarası: ";
            SetColor(15);
            cin >> no;
            if (no >= 1 && no <= (int)gorevler.size()) {
                gorevler.erase(gorevler.begin() + no - 1);
                gorevleriKaydet(gorevler);
                SetColor(12);
                cout << "🗑️ Görev silindi ve dosya güncellendi.\n";
                SetColor(15);
            } else {
                SetColor(12);
                cout << "❌ Geçersiz numara.\n";
                SetColor(15);
            }
            cin.ignore();
        }
        else if (secim == 4) {
            SetColor(13);
            cout << "👋 Programdan çıkılıyor...\n";
            SetColor(15);
            break;
        }
        else {
            SetColor(12);
            cout << "❌ Geçersiz seçim!\n";
            SetColor(15);
        }
    }
    return 0;
}
