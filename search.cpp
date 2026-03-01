#include "Trie.cpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

using std::cin;
using std::cout;
using std::endl;
using std::ifstream;
using std::transform;

/// @brief Initializes trie and populate with dictionary data.
///         Prompts user for search term and returns any full or partial matches.
///         If no matches found, returns top three closest word recomendations.
/// @return 0 if closed correctly
int main()
{

    Trie trie;

    ifstream dictFile("data/Dictionary.txt");

    // Check if file opened successfully:
    if (!dictFile.is_open())
    {
        cout << "Error: Could not open Dictionary.txt" << endl;
        return 1;
    }

    // Read each word from the file and insert into trie:
    string word;
    while (getline(dictFile, word))
    {
        trie.insert(word);
    }

    dictFile.close(); // Close the file.

    // // Print trie (not required):
    // cout << "Printing trie..." << endl;
    // trie.printTrie();

    bool quitRequestedByUser = false;
    string searchTerm = "";
    while (!quitRequestedByUser)
    {
        cout << "Please type search queries (or press enter to quit): ";
        getline(cin, searchTerm);
        cout << endl;

        if (searchTerm.length() == 0)
        {
            quitRequestedByUser = true;
            continue;
        }

        vector<string> matches = trie.findPartialMatches(searchTerm);

        cout << "Number of words starting with '" << searchTerm << "': " << matches.size() << " found" << endl;

        // If any matches were found, display them:
        if (matches.size() > 0)
        {
            cout << "Your options are:" << endl;

            for (auto word : matches)
                cout << word << endl;
        }
        // Else no matches were found, display closest recommendations:
        else
        {
            cout << "No matches found..." << endl;

            vector<string> potentialMatches = trie.findClosestRecommendations(searchTerm);

            if (potentialMatches.size() > 0)
            {
                cout << "Do you mean:" << endl;

                for (auto word : potentialMatches)
                    cout << word << endl;
            }
        }

        cout << "*************************" << endl;
    }

    cout << "Closing application..." << endl;
    return 0;
}