#include "cell.h"
#include <stdexcept>
using namespace std;

Cell::Cell() : index(0) {}

Cell::Cell(const Cell &other) : index(other.index)
{
    for (int i = 0; i < index; ++i)
    {
        stack[i] = other.stack[i];
    }
}

bool Cell::canPush(const Piece &piece)
{
    return index < NB_SIZE && (index == 0 || stack[index - 1].getSize() < piece.getSize());
}

void Cell::push(const Piece &piece)
{
    if (canPush(piece))
    {
        stack[index++] = piece;
    }
    else
    {
        throw runtime_error("On peut pas push: esoit la pile est pleine soit la pièce est trop");
    }
}

bool Cell::canPop()
{
    return index > 0; // La pile est non vide si index > 0`
}

Piece &Cell::pop()
{
    if (canPop())
    {
        return stack[--index];
    }
    throw runtime_error("On peut rien pop car la pile est vide");
}

Piece &Cell::peek()
{
    if (index > 0)
    {
        return stack[index - 1];
    }
    throw runtime_error("On peut pas peek si la pile est vide");
}

Cell &Cell::operator=(const Cell &other)
{
    if (this != &other)
    {
        index = other.index;
        for (int i = 0; i < index; ++i)
        {
            stack[i] = other.stack[i];
        }
    }
    return *this;
}
