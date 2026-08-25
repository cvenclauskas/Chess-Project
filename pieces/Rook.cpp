#include "Rook.h"
#include "Tile.h"

sf::Texture Rook::whiteRookTexture = []()
	{sf::Texture t;
t.loadFromFile("assets/wrook.png");
return t;
	}();
sf::Texture Rook::blackRookTexture = []()
	{sf::Texture t;
t.loadFromFile("assets/brook.png");
return t;
	}();

Rook::Rook(Team team, sf::Vector2i location) noexcept : Piece(team, location, team == WHITE ? whiteRookTexture : blackRookTexture)
{
	this->location[0] = location.x;
	this->location[1] = location.y;
}


std::vector<sf::Vector2i> Rook::getPossibleMoves(const Tile tiles[8][8]) const
{
	std::vector<sf::Vector2i> moves;

	const int directions[4][2] =
	{
		{-1, 0},	//left
		{1, 0},		//right
		{0, 1},		//up
		{0, -1}		//down
	};

	for (const auto& direction : directions)
	{
		auto directionalMoves = getMovesInDirection(tiles, direction[0], direction[1]);
		moves.insert(moves.end(), directionalMoves.begin(), directionalMoves.end());
	}

	return moves;
}
