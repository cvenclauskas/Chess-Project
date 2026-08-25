#pragma once
#include "Piece.h"

class Pawn : public Piece
{
	public:
		Pawn(Team team, sf::Vector2i location) noexcept;
		~Pawn() override = default;
		std::vector<sf::Vector2i> getPossibleMoves(const Tile tiles[8][8]) const override;

	private:
		static sf::Texture whitePawnTexture;
		static sf::Texture blackPawnTexture;
};
