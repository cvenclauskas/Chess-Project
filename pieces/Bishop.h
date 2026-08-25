#pragma once
#include "Piece.h"

class Bishop : public Piece
{
public:
	Bishop(Team team, sf::Vector2i location) noexcept;
	~Bishop() override = default;
	std::vector<sf::Vector2i> getPossibleMoves(const Tile tiles[8][8]) const override;

private:
	static sf::Texture whiteBishopTexture;
	static sf::Texture blackBishopTexture;
};

