#pragma once
#include <SFML/Graphics.hpp>
#include "Tile.h"
#include "Piece.h"
#include "pieces\Pawn.h"
#include "pieces\Queen.h"
#include "pieces\Knight.h"
#include "pieces\Bishop.h"
#include "pieces\Rook.h"
#include "pieces\King.h"
#include <memory>

class Board
{
	private:

		//GLOBAL GAME RULES
		//white goes first
		Team currentTurn = WHITE;


		static sf::Color lightTileColor;
		static sf::Color darkTileColor;
		static float tileSize;
		sf::RenderWindow window;
		// representation of the board using tile objects
		Tile tiles[8][8];
		void placePiecesDefault();
		Tile* selectedTile = nullptr;
		void selectTile(int row, int col);

		void movePiece(Tile* from, Tile* to);

		static sf::Font tnr;


		void clearMovables();
		void markMovables(const std::vector<sf::Vector2i>& moves);

	public:
		Board();
		void renderBoard();
		std::vector<std::unique_ptr<Piece>> activePieces;

		Team getCurrentTurn() const;
		void switchTurn();

		void handleInput();

		//bool isInCheck(Team team);
		//bool isCheckmate(Team team);


};