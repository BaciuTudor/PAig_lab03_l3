#include "problema4.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

namespace Problema4 {

    string toUpper(string str) {
        transform(str.begin(), str.end(), str.begin(), ::toupper);
        return str;
    }
    
    void run() {
        cout << "=== JOC: GHICEȘTE NUMĂRUL ===\n\n";
        cout << "Acest program va încerca să ghicească numărul la care vă gândiți.\n";
        cout << "Folosește algoritmul de căutare binară pentru a fi eficient.\n\n";
        
        int n;
        cout << "Introduceți numărul maxim (n): ";
        cin >> n;
        
        if (n < 1) {
            cout << "Numărul trebuie să fie pozitiv!\n";
            return;
        }
        
        cout << "\n=== INSTRUCȚIUNI ===\n";
        cout << "1. Gândiți-vă la un număr între 1 și " << n << "\n";
        cout << "2. Calculatorul va face o serie de încercări\n";
        cout << "3. Răspundeți cu:\n";
        cout << "   - 'MARE'  dacă numărul meu este prea mare\n";
        cout << "   - 'MIC'   dacă numărul meu este prea mic\n";
        cout << "   - 'BRAVO' dacă am ghicit corect\n";
        cout << "   - 'STOP'  pentru a termina jocul\n\n";
        
        cout << "Apăsați Enter când sunteți gata...";
        cin.ignore();
        cin.get();
        
        int stanga = 1;
        int dreapta = n;
        int incercari = 0;
        string feedback;
        
        cout << "\n=== ÎNCEPEM JOCUL ===\n\n";
        
        while (stanga <= dreapta) {
            incercari++;
            int guess = stanga + (dreapta - stanga) / 2;
            
            cout << "Încercarea #" << incercari << ": Este " << guess << "? ";
            getline(cin, feedback);
            feedback = toUpper(feedback);
            
            if (feedback == "STOP") {
                cout << "\nJoc terminat la cerere. La revedere!\n";
                return;
            }
            
            if (feedback == "BRAVO") {
                cout << "\n=== FELICITĂRI! ===\n";
                cout << "Am ghicit numărul " << guess << " în " << incercari << " încercări!\n";
                
                // Calculăm numărul teoretic maxim de încercări
                int maximTeoretic = 0;
                int temp = n;
                while (temp > 0) {
                    maximTeoretic++;
                    temp /= 2;
                }
                
                cout << "Numărul maxim teoretic de încercări: " << maximTeoretic << "\n";
                if (incercari <= maximTeoretic) {
                    cout << "Algoritmul a fost optim! ✓\n";
                }
                return;
            }
            else if (feedback == "MARE") {
                cout << "  → Prea mare, ajustez limita superioară.\n";
                dreapta = guess - 1;
            }
            else if (feedback == "MIC") {
                cout << "  → Prea mic, ajustez limita inferioară.\n";
                stanga = guess + 1;
            }
            else {
                cout << "  → Nu am înțeles. Folosiți MARE, MIC, sau BRAVO.\n";
                incercari--; // Nu numărăm această încercare
            }
        }
        
        cout << "\n*** EROARE: Nu mai există numere de ghicit! ***\n";
        cout << "Probabil ați dat răspunsuri inconsistente.\n";
        
        // Oferim posibilitatea de a juca din nou
        char opt;
        cout << "\nDoriți să jucați din nou? (d/n): ";
        cin >> opt;
        if (opt == 'd' || opt == 'D') {
            run();
        }
    }
}