#include "problema2.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>

using namespace std;
using namespace std::chrono;

namespace Problema2 {

    /**
     * Căutare binară clasică (Divide în 2)
     */
    int binarySearch(const vector<int>& arr, int stanga, int dreapta, int x) {
        if (stanga > dreapta) return -1;
        
        int mijloc = stanga + (dreapta - stanga) / 2;
        
        if (arr[mijloc] == x) return mijloc;
        if (arr[mijloc] < x)
            return binarySearch(arr, mijloc + 1, dreapta, x);
        else
            return binarySearch(arr, stanga, mijloc - 1, x);
    }
    
    /**
     * Căutare ternară (Divide în 3)
     */
    int ternarySearch(const vector<int>& arr, int stanga, int dreapta, int x) {
        if (stanga > dreapta) return -1;
        
        int mid1 = stanga + (dreapta - stanga) / 3;
        int mid2 = dreapta - (dreapta - stanga) / 3;
        
        if (arr[mid1] == x) return mid1;
        if (arr[mid2] == x) return mid2;
        
        if (x < arr[mid1])
            return ternarySearch(arr, stanga, mid1 - 1, x);
        else if (x > arr[mid2])
            return ternarySearch(arr, mid2 + 1, dreapta, x);
        else
            return ternarySearch(arr, mid1 + 1, mid2 - 1, x);
    }
    
    /**
     * Căutare binară iterativă
     */
    int binarySearchIterativ(const vector<int>& arr, int x) {
        int stanga = 0;
        int dreapta = arr.size() - 1;
        
        while (stanga <= dreapta) {
            int mijloc = stanga + (dreapta - stanga) / 2;
            
            if (arr[mijloc] == x) return mijloc;
            if (arr[mijloc] < x)
                stanga = mijloc + 1;
            else
                dreapta = mijloc - 1;
        }
        return -1;
    }
    
    /**
     * Căutare liniară (pentru comparație)
     */
    int linearSearch(const vector<int>& arr, int x) {
        for (size_t i = 0; i < arr.size(); i++) {
            if (arr[i] == x) return i;
        }
        return -1;
    }
    
    void creazaFisierExemplu() {
        string folderDate = "Problema2_CautareBinara/date/";
        string inputFile = folderDate + "input.txt";
        
        system("mkdir -p Problema2_CautareBinara/date");
        
        ifstream test(inputFile);
        if (!test.good()) {
            ofstream out(inputFile);
            out << "8\n";
            out << "1 4 5 8 12 15 18 25\n";
            out << "18\n";
            out.close();
            cout << "S-a creat fișier exemplu: " << inputFile << endl;
        }
        test.close();
    }
    
    void comparaPerformanta() {
        cout << "\n=== COMPARAȚIE DE PERFORMANȚĂ ===\n";
        cout << "Dimensiune  |  Linear  |  Binary  |  Ternary\n";
        cout << "------------|----------|----------|----------\n";
        
        vector<int> dimensiuni = {1000000, 10000000, 50000000};
        random_device rd;
        mt19937 gen(42); // Seed fix pentru reproductibilitate
        
        for (int dim : dimensiuni) {
            // Generăm vector sortat
            vector<int> arr(dim);
            uniform_int_distribution<> distrib(0, dim * 10);
            
            for (int i = 0; i < dim; i++) {
                arr[i] = distrib(gen);
            }
            sort(arr.begin(), arr.end());
            
            int x = arr[dim / 2]; // Căutăm un element care există
            
            // Linear Search
            auto start = high_resolution_clock::now();
            linearSearch(arr, x);
            auto end = high_resolution_clock::now();
            long long linearTime = duration_cast<milliseconds>(end - start).count();
            
            // Binary Search
            start = high_resolution_clock::now();
            binarySearch(arr, 0, dim - 1, x);
            end = high_resolution_clock::now();
            long long binaryTime = duration_cast<milliseconds>(end - start).count();
            
            // Ternary Search
            start = high_resolution_clock::now();
            ternarySearch(arr, 0, dim - 1, x);
            end = high_resolution_clock::now();
            long long ternaryTime = duration_cast<milliseconds>(end - start).count();
            
            cout << dim << "  |  " 
                 << linearTime << " ms  |  "
                 << binaryTime << " ms  |  "
                 << ternaryTime << " ms\n";
        }
    }
    
    void run() {
        creazaFisierExemplu();
        
        string folderDate = "Problema2_CautareBinara/date/";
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
        
        int x;
        inFile >> x;
        inFile.close();
        
        // Verificăm dacă vectorul e sortat
        if (!is_sorted(numbers.begin(), numbers.end())) {
            cout << "Vectorul nu e sortat! Se sortează automat...\n";
            sort(numbers.begin(), numbers.end());
        }
        
        cout << "Vector sortat: ";
        for (int num : numbers) {
            cout << num << " ";
        }
        cout << "\nValoare căutată: " << x << "\n" << endl;
        
        // Testăm toate variantele
        int pos1 = binarySearch(numbers, 0, n - 1, x);
        int pos2 = ternarySearch(numbers, 0, n - 1, x);
        int pos3 = binarySearchIterativ(numbers, x);
        int pos4 = linearSearch(numbers, x);
        
        outFile << "=== REZULTATE CĂUTARE ===\n";
        outFile << "Valoare căutată: " << x << "\n\n";
        
        outFile << "1. Căutare binară (recursiv): ";
        if (pos1 != -1) outFile << "găsit la poziția " << pos1 << "\n";
        else outFile << "nu a fost găsit\n";
        
        outFile << "2. Căutare ternară: ";
        if (pos2 != -1) outFile << "găsit la poziția " << pos2 << "\n";
        else outFile << "nu a fost găsit\n";
        
        outFile << "3. Căutare binară (iterativ): ";
        if (pos3 != -1) outFile << "găsit la poziția " << pos3 << "\n";
        else outFile << "nu a fost găsit\n";
        
        outFile << "4. Căutare liniară: ";
        if (pos4 != -1) outFile << "găsit la poziția " << pos4 << "\n";
        else outFile << "nu a fost găsit\n";
        
        outFile.close();
        
        // Afișare pe ecran
        cout << "REZULTATE:\n";
        cout << "Căutare binară: poziția " << pos1 << endl;
        cout << "Căutare ternară: poziția " << pos2 << endl;
        cout << "Căutare binară (iterativ): poziția " << pos3 << endl;
        cout << "Căutare liniară: poziția " << pos4 << endl;
        cout << "\nRezultate salvate în " << outputFile << endl;
        
        // Opțional: comparație de performanță
        char opt;
        cout << "\nDoriți să rulați comparația de performanță? (d/n): ";
        cin >> opt;
        if (opt == 'd' || opt == 'D') {
            comparaPerformanta();
        }
    }
}