#include "Queen.h"
#include "Tile.h"

sf::Texture Queen::whiteQueenTexture = []()
	{sf::Texture t;
t.loadFromFile("assets/wqueen.png");
return t;
	}();
sf::Texture Queen::blackQueenTexture = []()
	{sf::Texture t;
t.loadFromFile("assets/bqueen.png");
return t;
	}();

Queen::Queen(Team team, sf::Vector2i location) noexcept : Piece(team, location, team == WHITE ? whiteQueenTexture : blackQueenTexture)
{
	this->location[0] = location.x;
	this->location[1] = location.y;
}


std::vector<sf::Vector2i> Queen::getPossibleMoves(const Tile tiles[8][8]) const
{
	std::vector<sf::Vector2i> moves;

	const int directions[8][2] =
	{
		{-1, 0},	//left
		{1, 0},		//right
		{-1, 1},	//upleft
		{1, 1},		//upright
		{-1, -1},	//downleft
		{1, -1},	//downright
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
