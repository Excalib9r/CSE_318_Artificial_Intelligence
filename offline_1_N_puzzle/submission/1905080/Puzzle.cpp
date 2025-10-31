#include <bits/stdc++.h>

using namespace std;
class Puzzle
{
    int **arr;
    int size;
    int blank_row;
    int blank_col;
    Puzzle *parent;
    int manhattandis;
    int hammingdis;
    int actualCost;
    int functionCost;

    void manhatdis()
    {
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                if (arr[i][j] == 0)
                {
                    blank_row = i;
                    blank_col = j;
                }
                else
                {
                    int value = arr[i][j];
                    int goalRow = (value - 1) / size;
                    int goalcol = (value - 1) % size;
                    manhattandis += abs(i - goalRow) + abs(j - goalcol);
                }
            }
        }
    }

    void hamdis()
    {
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                if (arr[i][j] != 0)
                {
                    if (arr[i][j] != (i * size + j + 1))
                        hammingdis++;
                }
            }
        }
    }

public:
    Puzzle(int **arr, int size)
    {
        manhattandis = 0;
        hammingdis = 0;
        actualCost = 0;
        this->arr = arr;
        this->size = size;
        parent = NULL;
        manhatdis();
        hamdis();
    }

    void setParent(Puzzle *parent)
    {
        this->parent = parent;
        actualCost = parent->getActualCost() + 1;
    }

    int getManhattandis()
    {
        return manhattandis;
    }

    int getHammingdis()
    {
        return hammingdis;
    }

    int getBlankRow()
    {
        return blank_row;
    }

    int getBlankCol()
    {
        return blank_col;
    }

    int **getArray()
    {
        return arr;
    }

    void printArray()
    {
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                cout << arr[i][j] << " ";
            }
            cout << "\n";
        }
        cout << endl;
    }

    int getActualCost()
    {
        return actualCost;
    }

    void setPriorityFunction()
    {
        // functionCost = actualCost + manhattandis;
        functionCost = actualCost + hammingdis;
    }

    int getFunctionCost()
    {
        return functionCost;
    }

    Puzzle *getParent()
    {
        return parent;
    }

    ~Puzzle()
    {
        for (int i = 0; i < size; i++)
        {
            delete arr[i];
        }
        delete arr;
    }
};

// class Compare
// {
// public:
//     bool operator()(Puzzle *first, Puzzle *second)
//     {
//         if (first->getFunctionCost() > second->getFunctionCost())
//         {
//             return true;
//         }
//         else if ((first->getFunctionCost() == second->getFunctionCost()) && (first->getManhattandis() > second->getManhattandis()))
//         {
//             return true;
//         }
//         return false;
//     }
// };

class Compare
{
public:
    bool operator()(Puzzle *first, Puzzle *second)
    {
        if (first->getFunctionCost() > second->getFunctionCost())
        {
            return true;
        }
        else if ((first->getFunctionCost() == second->getFunctionCost()) && (first->getHammingdis() > second->getHammingdis()))
        {
            return true;
        }
        return false;
    }
};

