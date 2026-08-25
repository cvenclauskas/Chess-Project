#pragma once
#include "Piece.h"

class Knight : public Piece
{
public:
	Knight(Team team, sf::Vector2i location) noexcept;
	~Knight() override = default;
	std::vector<sf::Vector2i> getPossibleMoves(const Tile tiles[8][8]) const override;

private:
	static sf::Texture whiteKnightTexture;
	static sf::Texture blackKnightTexture;
};
