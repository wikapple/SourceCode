#include <climits>

#ifndef NODE_CPP_INCLUDED
#define NODE_CPP_INCLUDED

class Node
{
private:
    static constexpr unsigned ASCII_MIN = 32;
    static constexpr unsigned ASCII_MAX = 126;
    static constexpr unsigned CAPACITY = ASCII_MAX - ASCII_MIN + 1;

    Node **children = new Node *[CAPACITY];
    unsigned childCount = 0;
    bool isComplete = false;
    Node *parent = nullptr;

    static int toIndex(unsigned asciiIndex)
    {
        if (asciiIndex < ASCII_MIN || asciiIndex > ASCII_MAX)
            return -1;
        return static_cast<int>(asciiIndex - ASCII_MIN);
    }

    void initializeChildrenArray()
    {
        for (unsigned i = 0; i < CAPACITY; i++)
            children[i] = nullptr;
    }

public:
    static char toChar(unsigned index)
    {
        return static_cast<char>(index + ASCII_MIN);
    }

    static bool isPrintableAscii(unsigned c)
    {
        return c >= ASCII_MIN && c <= ASCII_MAX;
    }

    unsigned getCapacity() const { return CAPACITY; }
    unsigned getChildCount() const { return childCount; }
    bool getIsComplete() const { return isComplete; }
    void setIsComplete(bool v) { isComplete = v; }
    Node *getParent() const { return parent; }
    Node(Node *parent) : parent(parent) { initializeChildrenArray(); }

    bool hasChildByIndex(unsigned index) const
    {
        return index < CAPACITY && children[index] != nullptr;
    }

    bool hasChildByChar(unsigned asciiIndex) const
    {
        int index = toIndex(asciiIndex);
        return index >= 0 && children[index] != nullptr;
    }

    Node *getChildByAsciiIndex(unsigned asciiIndex) const
    {
        int index = toIndex(asciiIndex);
        return (index >= 0) ? children[index] : nullptr;
    }

    Node *insertChild(unsigned asciiIndex)
    {
        int index = toIndex(asciiIndex);
        if (index < 0)
            return nullptr;

        if (children[index] == nullptr)
        {
            children[index] = new Node(this);
            childCount++;
        }
        return children[index];
    }

    Node *getChildByIndex(unsigned index) const
    {
        return (index < CAPACITY) ? children[index] : nullptr;
    }

    ~Node()
    {
        for (unsigned i = 0; i < CAPACITY; i++)
            delete children[i];
        delete[] children;
    }

    Node(const Node &) = delete;
    Node &operator=(const Node &) = delete;
};

#endif