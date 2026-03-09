#include "problema5.h"
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

namespace Problema5 {

    /**
     * Metoda recursivă Divide et Impera pentru suma pătratelor
     */
    long long sumaPatrateRecursiv(const vector<int>& arr, int stanga, int dreapta) {
        // Caz de bază: un singur element
        if (stanga == dreapta) {
            return (long long)arr[stanga] * arr[stanga];
        }
        
        // DIVIDE
        int mijloc = stanga + (dreapta - stanga) / 2;
        
        // CONQUER
        long long sumaStanga = sumaPatrateRecursiv(arr, stanga, mijloc);
        long long sumaDreapta = sumaPatrateRecursiv(arr, mijloc + 1, dreapta);
        
        // IMPERA
        return sumaStanga + sumaDreapta;
    }
    
    /**
     * Metoda iterativă pentru suma pătratelor
     */
    long long sumaPatrateIterativ(const vector<int>& arr) {
        long long suma = 0;
        for (int num : arr) {
            suma += (long long)num * num;
        }
        return suma;
    }
    
    void creazaFisierExemplu() {
        string folderDate = "Problema5_SumaPatrate/date/";
        string inputFile = folderDate + "input.txt";
        
        system("mkdir -p Problema5_SumaPatrate/date");
        
        ifstream test(inputFile);
        if (!test.good()) {
            ofstream out(inputFile);
            out << "4\n";
            out << "7 1 5 3\n";
            out.close();
            cout << "S-a creat fișier exemplu: " << inputFile << endl;
        }
        test.close();
    }
    
    void run() {
        creazaFisierExemplu();
        
        string folderDate = "Problema5_SumaPatrate/date/";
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
        cout << "\n\n";
        
        // Calculăm suma pătratelor
        long long sumaRecursiva = sumaPatrateRecursiv(numbers, 0, n - 1);
        long long sumaIterativa = sumaPatrateIterativ(numbers);
        
        // Verificăm corectitudinea
        cout << "Calcul manual:\n";
        cout << "7² = 49\n";
        cout << "1² = 1\n";
        cout << "5² = 25\n";
        cout << "3² = 9\n";
        cout << "Total: 49 + 1 + 25 + 9 = 84\n\n";
        
        outFile << "=== SUMA