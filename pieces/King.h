#pragma once
#include "Piece.h"

class King : public Piece
{
public:
	King(Team team, sf::Vector2i location) noexcept;
	~King() override = default;
	std::vector<sf::Vector2i> getPossibleMoves(const Tile tiles[8][8]) const override;

private:
	static sf::Texture whiteKingTexture;
	static sf::Texture blackKingTexture;
};

