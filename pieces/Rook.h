#pragma once
#include "Piece.h"

class Rook : public Piece
{
public:
	Rook(Team team, sf::Vector2i location) noexcept;
	~Rook() override = default;
	std::vector<sf::Vector2i> getPossibleMoves(const Tile tiles[8][8]) const override;

private:
	static sf::Texture whiteRookTexture;
	static sf::Texture blackRookTexture;
};

