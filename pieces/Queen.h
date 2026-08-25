#pragma once
#include "Piece.h"

class Queen : public Piece
{
public:
	Queen(Team team, sf::Vector2i location) noexcept;
	~Queen() override = default;
	std::vector<sf::Vector2i> getPossibleMoves(const Tile tiles[8][8]) const override;

private:
	static sf::Texture whiteQueenTexture;
	static sf::Texture blackQueenTexture;
};

