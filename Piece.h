#pragma once
#include <SFML/Graphics.hpp>
enum Team { WHITE, BLACK };

class Tile;

class Piece
{
	public:
		int location[2];
		bool isSelected;
		explicit Piece(Team	team) noexcept;
		virtual ~Piece() = default;

		Team getTeam() const noexcept
		{ 
			return team; 
		}

		Piece(Team team, sf::Vector2i location, sf::Texture& texture);

		void renderPiece(sf::RenderWindow& window);

		void setTile(Tile* tile) noexcept
		{
			this->tile = tile;
		}

		virtual std::vector<sf::Vector2i> getPossibleMoves(const Tile tiles[8][8]) const = 0;

		std::vector<sf::Vector2i> getMovesInDirection(const Tile tiles[8][8], int rowDirection, int colDirection, const int range = 100) const;
		
		
		void setLocation(sf::Vector2i newLocation);

		bool isEnemy(const Piece* other) const
		{
			//check if its a piece, then check if its an enemy
			return other != nullptr && other->getTeam() != team;
		}



protected:
	Team team;
	sf::Sprite pieceSprite;
	Tile* tile = nullptr;
};

