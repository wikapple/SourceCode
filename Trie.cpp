#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <climits>
#include "Node.cpp"
using std::cout;
using std::endl;
using std::string;
using std::vector;

#ifndef TRIE_CPP_INCLUDED
#define TRIE_CPP_INCLUDED

class Trie
{
private:
    Node *root;

    /// @brief Calls recursive printCompletedWords override method to print all complete words in the trie.
    void printCompleteWords()
    {
        string path = "";
        printCompleteWords(root, path);
    }

    /// @brief Recursive function that prints the word at the current Node before recursively calling itself for each valid child node.
    /// @param currentNode The current node being evaluated.
    /// @param path The base string corresponding the the current text being evaluated.
    void printCompleteWords(Node *currentNode, string &path)
    {
        if (currentNode->getIsComplete())
            cout << "-- " << path << " --" << endl;

        if (currentNode->getChildCount() == 0)
        {
            return;
        }

        for (unsigned i = 0; i < currentNode->getCapacity(); i++)
        {

            if (Node *child = currentNode->getChildByIndex(i))
            {
                path.push_back(Node::toChar(i));
                printCompleteWords(child, path);
                path.pop_back();
            }
        }
    }

    /// @brief Finds Node corresponding to the searchTerm, if a corresponding Node exists.
    /// @param searchTerm string to search for.
    /// @return pointer reference to the Node represneting the searchTerm, or null if no matching Node found.
    Node *findNode(string searchTerm)
    {
        Node *temp = root;

        for (char c : searchTerm)
        {
            temp = temp->getChildByAsciiIndex(static_cast<unsigned>(c));

            if (temp == nullptr)
                return nullptr;
        }

        return temp;
    }

    /// @brief return object to return both Node and it's depth (string length).
    struct SearchResult
    {
        Node *node;
        size_t depth;
    };

    /// @brief Starting at the beginning of the string, checks if each character has a valid corresponding trie Node. Returns the last valid (non-null) Node.
    /// @param searchTerm The string being evaluated.
    /// @return Returns the last non-null Node in the trie for a given string and its depth. If the full string exists in the trie, returns the last Node
    SearchResult findLastValidNode(string searchTerm)
    {
        Node *trailingNode = nullptr;
        Node *temp = root;
        size_t depth = 0;

        for (char c : searchTerm)
        {
            trailingNode = temp;
            temp = temp->getChildByAsciiIndex(static_cast<unsigned>(c));

            if (temp == nullptr)
                return {trailingNode, depth};

            depth++;
        }

        return {temp, depth};
    }

    /// @brief Recursive function that adds all complete words below the given Node to a string vector.
    /// @param currentNode The current Node being evaluated.
    /// @param path The base string corresponding to the current Node.
    /// @param completeWordList Vector of complete words being built. Passed by reference to each recursive call.
    /// @param maxMatchCount Optional max number of words to add to the completeWordList before stopping.
    /// @param useMaxCount Boolean flag to determine if max match count is used. Defaults to false to get all completed words.
    /// @param childNodeToIgnore Optional pointer reference to ignore when adding words to list. Used to skip already traversed words.
    void addCompletedWords(Node *currentNode, string &path, vector<string> &completeWordList, unsigned maxMatchCount = UINT_MAX, bool useMaxCount = false, Node *childNodeToIgnore = nullptr)
    {

        if (currentNode->getIsComplete())
            completeWordList.push_back(path);

        if (currentNode->getChildCount() == 0)
        {
            return;
        }

        for (unsigned i = 0; i < currentNode->getCapacity(); i++)
        {
            if (useMaxCount && completeWordList.size() >= maxMatchCount)
                break;

            if (Node *child = currentNode->getChildByIndex(i))
            {
                // skip the childNodeToIgnore (used to skip already added Nodes)
                if (child == childNodeToIgnore)
                    continue;

                path.push_back(Node::toChar(i));
                addCompletedWords(child, path, completeWordList, maxMatchCount, useMaxCount, nullptr);
                path.pop_back();
            }
        }
    }

public:
    /// @brief Constructor initializes root Node.
    Trie()
    {
        root = new Node(nullptr);
    }

    /// @brief Inserts a word into the Trie.
    /// @param newWord string being added to the Trie.
    void insert(string newWord)
    {
        // Reject unsafe strings with hidden control characters (\n,\t, etc...)
        for (unsigned char c : newWord)
            if (!Node::isPrintableAscii(c))
            {

                return;
            }

        Node *temp = root;

        for (unsigned char c : newWord)
        {
            temp = temp->insertChild(static_cast<unsigned>(c));
            if (temp == nullptr)
                return;
        }

        temp->setIsComplete(true);
    }

    /// @brief Finds all full and partial matches to the filter string.
    /// @param filter string being searched for.
    /// @return String vector of all complete and partial matches to the filter string.
    vector<string> findPartialMatches(string filter)
    {
        vector<string> wordMatchList;

        Node *targetNode = findNode(filter);

        if (targetNode == nullptr)
            return wordMatchList;

        addCompletedWords(targetNode, filter, wordMatchList);

        return wordMatchList;
    }

    /// @brief Finds the closest trie node recommendations to the filter string.
    /// @param filter The string being compared.
    /// @param resultCount Optional parameter to determine how many recommendations to return.
    /// @return String vector for the closest recomendations
    vector<string> findClosestRecommendations(string filter, size_t resultCount = 3)
    {
        vector<string> resultList;

        // Find the leaf node for the filter string:
        auto [currentNode, trimIndex] = findLastValidNode(filter);

        Node *previousNode = nullptr;

        // Continue checking for word recomendations until we have passed the trie root node, or our resultCount is met:
        while (currentNode != nullptr && resultList.size() < resultCount)
        {
            if (trimIndex <= filter.size())
                filter = filter.substr(0, trimIndex);                                            // Trim the filter to the Node depth
            addCompletedWords(currentNode, filter, resultList, resultCount, true, previousNode); // Add any complete words

            trimIndex = trimIndex > 0 ? trimIndex-- : trimIndex;
            previousNode = currentNode;
            currentNode = currentNode->getParent(); // Work our way up the trie from the current Node.
        }

        return resultList;
    }

    /// @brief Prints all words in the trie.
    void printTrie()
    {

        if (root->getChildCount() == 0)
        {
            cout << "***The trie is empty***" << endl;
            return;
        }

        printCompleteWords();

        cout << "***END***" << endl;
    }

    /// @brief
    ~Trie()
    {
        delete root;
    }
};

#endif