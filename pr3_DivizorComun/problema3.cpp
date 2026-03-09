#include "problema3.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>

using namespace std;

namespace Problema3 {

    /**
     * Algoritmul lui Euclid pentru GCD a două numere
     */
    int gcdDouaNumere(int a, int b) {
        a = abs(a);
        b = abs(b);
        
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }
    
    /**
     * Metoda recursivă Divide et Impera pentru GCD
     */
    int findGcdRecursiv(const vector<int>& arr, int stanga, int dreapta) {
        // Caz de bază: un singur element
        if (stanga == dreapta) {
            return arr[stanga];
        }
        
        // DIVIDE
        int mijloc = stanga + (dreapta - stanga) / 2;
        
        // CONQUER
        int gcdStanga = findGcdRecursiv(arr, stanga, mijloc);
        int gcdDreapta = findGcdRecursiv(arr, mijloc + 1, dreapta);
        
        // IMPERA
        return gcdDouaNumere(gcdStanga, gcdDreapta);
    }
    
    /**
     * Metoda iterativă pentru GCD
     */
    int findGcdIterativ(const vector<int>& arr) {
        if (arr.empty()) return 0;
        
        int result = arr[0];
        for (size_t i = 1; i < arr.size(); i++) {
            result = gcdDouaNumere(result, arr[i]);
        }
        return result;
    }
    
    void creazaFisierExemplu() {
        string folderDate = "Problema3_GCD/date/";
        string inputFile = folderDate + "input.txt";
        
        system("mkdir -p Problema3_GCD/date");
        
        ifstream test(inputFile);
        if (!test.good()) {
            ofstream out(inputFile);
            out << "3\n";
            out << "125 75 1500\n";
            out.close();
            cout << "S-a creat fișier exemplu: " << inputFile << endl;
        }
        test.close();
    }
    
    void run() {
        creazaFisierExemplu();
        
        string folderDate = "Problema3_GCD/date/";
        string inputFile = folderDate + "input.txt";
        string outputFile = folderDate + "output.txt";
        
        ifstream inFile(inputFile);
        if (!inFile.is_open()) {
            cerr << "Eroare: Nu se poate deschide " << inputFile << endl;
            return;
        }
        
        ofstream outFile(outputFile);
        if (!outFile.is_open()) {
            cerr << "Eroare: Nu se poate deschide " << outputFile << endl;
            inFile.close();
            return;
        }
        
        int n;
        inFile >> n;
        
        vector<int> numbers(n);
        for (int i = 0; i < n; i++) {
            inFile >> numbers[i];
        }
        inFile.close();
        
        // Afișăm datele
        cout << "Vector: ";
        for (int num : numbers) {
            cout << num << " ";
        }
        cout << endl;
        
        // Calculăm GCD prin ambele metode
        int gcdRecursiv = findGcdRecursiv(numbers, 0, n - 1);
        int gcdIterativ = findGcdIterativ(numbers);
        
        outFile << "=== CEL MAI MARE DIVIZOR COMUN ===\n";
        outFile << "Vector: ";
        for (int num : numbers) outFile << num << " ";
        outFile << "\n\n";
        outFile << "Metoda Divide et Impera: " << gcdRecursiv << "\n";
        outFile << "Metoda Iterativă: " << gcdIterativ << "\n";
        
        outFile.close();
        
        // Afișare pe ecran
        cout << "\nREZULTATE:\n";
        cout << "GCD (Divide et Impera): " << gcdRecursiv << endl;
        cout << "GCD (Iterativ): " << gcdIterativ << endl;
        cout << "\nRezultate salvate în " << outputFile << endl;
        
        // Test cu alte exemple
        cout << "\n=== TESTE SUPLIMENTARE ===\n";
        vector<vector<int>> teste = {
            {48, 18, 30},
            {100, 25, 50, 75},
            {17, 19, 23} // numere prime între ele
        };
        
        for (size_t i = 0; i < teste.size(); i++) {
            int gcd = findGcdRecursiv(teste[i], 0, teste[i].size() - 1);
            cout << "Testul " << i+1 << ": ";
            for (int x : teste[i]) cout << x << " ";
            cout << "→ GCD = " << gcd << endl;
        }
    }
}