#include "../include/SearchEngine.h"

#include <iostream>
#include <chrono>

using namespace std;
using namespace std::chrono;

int main() {

    SearchEngine engine;

    engine.loadDocuments("data");

    engine.build();

    cout << "=========================================\n";
    cout << "     RapidSearch - Search Engine\n";
    cout << "=========================================\n\n";

    while (true) {

        cout << "\nSearch (:quit to exit): ";

        string word;
        getline(cin >> ws, word);

        if(word == ":quit") break;

        auto start = high_resolution_clock::now();

        engine.search(word);

        auto stop = high_resolution_clock::now();

        auto duration =
            duration_cast<microseconds>(stop - start);

        cout << "\nSearch Time : "
             << duration.count()
             << " us\n";
    }
    cout << "\n";
    engine.printCacheStats();
    return 0;
}