#include "problema1.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <climits>

using namespace std;

namespace Problema1 {

    struct MinMax {
        int minim;
        int maxim;
        
        MinMax() : minim(INT_MAX), maxim(INT_MIN) {}
        MinMax(int minVal, int maxVal) : minim(minVal), maxim(maxVal) {}
    };
    
    /**
     * Metoda recursivă Divide et Impera pentru determinarea
     * simultană a minimului și maximului
     */
    MinMax findMinMaxRecursiv(const vector<int>& arr, int stanga, int dreapta) {
        // Caz de bază: un singur element
        if (stanga == dreapta) {
            return MinMax(arr[stanga], arr[stanga]);
        }
        
        // Caz de bază: două elemente
        if (dreapta == stanga + 1) {
            if (arr[stanga] < arr[dreapta]) {
                return MinMax(arr[stanga], arr[dreapta]);
            } else {
                return MinMax(arr[dreapta], arr[stanga]);
            }
        }
        
        // DIVIDE: împărțim în două subprobleme
        int mijloc = stanga + (dreapta - stanga) / 2;
        
        // CONQUER: rezolvăm recursiv
        MinMax stangaResult = findMinMaxRecursiv(arr, stanga, mijloc);
        MinMax dreaptaResult = findMinMaxRecursiv(arr, mijloc + 1, dreapta);
        
        // IMPERA: combinăm soluțiile
        return MinMax(
            min(stangaResult.minim, dreaptaResult.minim),
            max(stangaResult.maxim, dreaptaResult.maxim)
        );
    }
    
    /**
     * Metoda iterativă pentru determinarea maximului
     */
    int findMaxIterativ(const vector<int>& arr) {
        if (arr.empty()) {
            throw runtime_error("Vectorul este gol!");
        }
        
        int maxVal = arr[0];
        for (size_t i = 1; i < arr.size(); i++) {
            if (arr[i] > maxVal) {
                maxVal = arr[i];
            }
        }
        return maxVal;
    }
    
    /**
     * Crează fișier de intrare exemplu dacă nu există
     */
    void creazaFisierExemplu() {
        string folderDate = "Problema1_MaximMinim/date/";
        string inputFile = folderDate + "input.txt";
        
        // Verificăm dacă folderul date există
        system("mkdir -p Problema1_MaximMinim/date");
        
        ifstream test(inputFile);
        if (!test.good()) {
            ofstream out(inputFile);
            out << "7\n";
            out << "3 1 8 2 7 3 5\n";
            out.close();
            cout << "S-a creat fișier exemplu: " << inputFile << endl;
        }
        test.close();
    }
    
    void run() {
        creazaFisierExemplu();
        
        string folderDate = "Problema1_MaximMinim/date/";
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
        
        // Afișăm datele citite
        cout << "Vector citit: ";
        for (int num : numbers) {
            cout << num << " ";
        }
        cout << "\n" << endl;
        
        // Soluție recursivă pentru Min și Max
        MinMax resultRecursiv = findMinMaxRecursiv(numbers, 0, n - 1);
        
        // Soluție iterativă pentru Max
        int maxIterativ = findMaxIterativ(numbers);
        
        // Scriem rezultatele
        outFile << "Metoda Divide et Impera:\n";
        outFile << "Minim = " << resultRecursiv.minim << "\n";
        outFile << "Maxim = " << resultRecursiv.maxim << "\n\n";
        outFile << "Metoda Iterativa:\n";
        outFile << "Maxim = " << maxIterativ << "\n";
        
        outFile.close();
        
        // Afișăm pe ecran
        cout << "REZULTATE:\n";
        cout << "Minim (Divide et Impera): " << resultRecursiv.minim << endl;
        cout << "Maxim (Divide et Impera): " << resultRecursiv.maxim << endl;
        cout << "Maxim (Iterativ): " << maxIterativ << endl;
        cout << "\nRezultate salvate în " << outputFile << endl;
    }
}