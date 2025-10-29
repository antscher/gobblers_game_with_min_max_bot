#include "piece.h"

Piece::Piece() : owner(NO_PLAYER), size(NONE) {}

Piece::Piece(Player owner, Size size)
{
    if (owner < NO_PLAYER || owner > PLAYER_2)
    {
        this->owner = NO_PLAYER;
    }
    else
    {
        this->owner = owner;
    }

    if (size < NONE || size > LARGE)
    {
        this->size = NONE;
    }
    else
    {
        this->size = size;
    }
}

Piece::Piece(const Piece &other) : owner(other.owner), size(other.size) {}

Player Piece::getOwner() const
{
    return owner;
}

Size Piece::getSize() const
{
    return size;
}

Piece &Piece::operator=(const Piece &other)
{
    if (this != &other)
    {
        owner = other.owner;
        size = other.size;
    }
    return *this;
}
