#include "Pawn.h"
#include "Tile.h"

sf::Texture Pawn::whitePawnTexture = []()
	{sf::Texture t;
	t.loadFromFile("assets/wpawn.png");
	return t;
	}();
sf::Texture Pawn::blackPawnTexture = []()
	{sf::Texture t;
t.loadFromFile("assets/bpawn.png");
return t;
	}();

Pawn::Pawn(Team team, sf::Vector2i location) noexcept : Piece(team, location, team == WHITE ? whitePawnTexture : blackPawnTexture)
{
	this->location[0] = location.x;
	this->location[1] = location.y;
}


std::vector<sf::Vector2i> Pawn::getPossibleMoves(const Tile tiles[8][8]) const
{
	std::vector<sf::Vector2i> moves;

	const int col = location[0];
	const int row = location[1];

	//white moves up black moves down
	const int dir = (team == WHITE) ? -1 : 1;
	const int forward1 = row + dir;

	if (forward1 >= 0 && forward1 < 8)
	{
		if (tiles[forward1][col].piece == nullptr)
		{
			moves.push_back(sf::Vector2i(col, forward1));
		}
		const int initialRow = (team == WHITE) ? 6 : 1;
		const int forward2 = row + (dir * 2);
		if (row == initialRow && forward2 >= 0 && forward2 < 8)
		{
			if (tiles[forward1][col].piece == nullptr && tiles[forward2][col].piece == nullptr)
			{
				moves.push_back(sf::Vector2i(col, forward2));
			}
		}

		for (int diag : {-1, 1})
		{
			int newCol = col + diag;

			if (newCol >= 0 && newCol < 8)
			{
				Piece* piece = tiles[forward1][newCol].piece;

				if (piece != nullptr && piece->isEnemy(this)) moves.push_back({ newCol, forward1 });
			}
		}
	}

	return moves;
}
