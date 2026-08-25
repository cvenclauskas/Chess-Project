#include "Knight.h"
#include "Tile.h"

sf::Texture Knight::whiteKnightTexture = []()
	{sf::Texture t;
t.loadFromFile("assets/wknight.png");
return t;
	}();
sf::Texture Knight::blackKnightTexture = []()
	{sf::Texture t;
t.loadFromFile("assets/bknight.png");
return t;
	}();

Knight::Knight(Team team, sf::Vector2i location) noexcept : Piece(team, location, team == WHITE ? whiteKnightTexture : blackKnightTexture)
{
	this->location[0] = location.x;
	this->location[1] = location.y;
}


std::vector<sf::Vector2i> Knight::getPossibleMoves(const Tile tiles[8][8]) const
{
	std::vector<sf::Vector2i> moves;

	const int col = location[0];
	const int row = location[1];

	//works a bit different to the other pieces. this one contains vector and length, since knights can sorta "jump"
	//still has 8 directions to check.
	const int directions[8][2] =
	{
		{-2, 1},	//left-left-up
		{2, 1},		//right-right-up
		{-1, 2},	//left-up-up
		{1, 2},		//right-up-up
		{-2, -1},	//left-ledt-down
		{2, -1},	//right-right-down
		{-1, -2},	//left-down-dwon
		{1, -2}		//right-down-down
	};

	for (const auto& direction : directions)
	{
		int newCol = col + direction[1];
		int newRow = row + direction[0];

		if (newCol >= 0 && newCol < 8 &&
			newRow >= 0 && newRow < 8)
		{
			if (tiles[newRow][newCol].piece == nullptr || tiles[newRow][newCol].piece->isEnemy(this))
			{
				moves.push_back(sf::Vector2i(newCol, newRow));
			}
		}
	}

	return moves;
}
