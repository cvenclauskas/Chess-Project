#include "Bishop.h"
#include "Tile.h"

sf::Texture Bishop::whiteBishopTexture = []()
	{sf::Texture t;
t.loadFromFile("assets/wbishop.png");
return t;
	}();
sf::Texture Bishop::blackBishopTexture = []()
	{sf::Texture t;
t.loadFromFile("assets/bbishop.png");
return t;
	}();

Bishop::Bishop(Team team, sf::Vector2i location) noexcept : Piece(team, location, team == WHITE ? whiteBishopTexture : blackBishopTexture)
{
	this->location[0] = location.x;
	this->location[1] = location.y;
}


std::vector<sf::Vector2i> Bishop::getPossibleMoves(const Tile tiles[8][8]) const
{
	std::vector<sf::Vector2i> moves;

	const int directions[4][2] =
	{
		{-1, 1},	//upleft
		{1, 1},		//upright
		{-1, -1},	//downleft
		{1, -1},	//downright
	};

	for (const auto& direction : directions)
	{
		auto directionalMoves = getMovesInDirection(tiles, direction[0], direction[1]);
		moves.insert(moves.end(), directionalMoves.begin(), directionalMoves.end());
	}

	return moves;
}
