//planning to restructure std::vector<sf::Vector2i> moves; to be a struct

#include "Piece.h"
#include "Tile.h"

Piece::Piece(Team team, sf::Vector2i location, sf::Texture& texture) : pieceSprite(texture)
{
	//set team
	this->team = team;
	//set inital coordinates
	this->location[0] = location.x;
	this->location[1] = location.y;

	// Use sf::Vector2f to set position with two floats
	pieceSprite.setPosition(sf::Vector2f(static_cast<float>(location.x * 80 + 70),
		static_cast<float>(location.y * 80 + 70)));
}

void Piece::renderPiece(sf::RenderWindow& window)
{
	window.draw(pieceSprite);
}

//checks all movable spaces along a vector, with a range. Set to above 8 for infinite, set to 1 for king.
//usable by bishop, queen, rook, king
std::vector<sf::Vector2i> Piece::getMovesInDirection(const Tile tiles[8][8], int rowDirection, int colDirection, const int range) const
{
	std::vector<sf::Vector2i> moves;

	int row = location[1] + rowDirection;
	int col = location[0] + colDirection;

	int dist = 0;
	while ((row >= 0 && row < 8 && col >= 0 && col < 8) && dist < range)
	{
		dist++;
		Piece* piece = tiles[row][col].piece;
		
		if (piece == nullptr)
		{
			moves.push_back({col, row});
		}
		else if (isEnemy(piece))
		{
			moves.push_back({col, row});
			break;
		}
		else 
		{
			break;
		}

		//add enemy detection here

		row += rowDirection;
		col += colDirection;
		
	}
	return moves;
}

void Piece::setLocation(sf::Vector2i newLocation)
{

	location[0] = newLocation.x;
	location[1] = newLocation.y;
	pieceSprite.setPosition(sf::Vector2f(static_cast<float>(location[0] * 80 + 70),
		static_cast<float>(location[1] * 80 + 70)));
}




