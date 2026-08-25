//temporary positions before adding support for various screen sizes

#include "Board.h"
#include <iostream>
#include <string>

using namespace std;

sf::Color Board::lightTileColor = sf::Color(240, 217, 181);
sf::Color Board::darkTileColor = sf::Color(181, 136, 99);
float Board::tileSize = 80.0f;
sf::Font Board::tnr;
const char letters[8] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };

Board::Board()
{
	//create window with size 1200x1200 and title
	window.create(sf::VideoMode({1200, 1200}), "Chess Test 1.0");

	//create 64 tile instance for checkerboard. store in double array of 8x8 for easy representation
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 8; ++j)
		{
			bool isLight = ((i + j) % 2 == 0);
			tiles[i][j] = Tile(isLight ? lightTileColor : darkTileColor, i, j);
		}
	}

	//add the pieces in their default positions
	placePiecesDefault();

	//load font
	tnr.openFromFile("Times New Roman.ttf");
	
}

void Board::renderBoard()
{
	
	sf::RectangleShape square(sf::Vector2f(static_cast<float>(tileSize), static_cast<float>(tileSize)));
	sf::Color lightColor(240, 217, 181);
	sf::Color darkColor(181, 136, 99);

	sf::RectangleShape border(sf::Vector2f(static_cast<float>(tileSize * 8) + 40, static_cast<float>(tileSize * 8) + 40));
	border.setPosition(sf::Vector2f(static_cast<float>(40), static_cast<float>(40)));
	border.setFillColor(sf::Color(101, 67, 33));
	

	while (window.isOpen())
	{
		handleInput();
		window.clear(sf::Color(72, 89, 71));
		for (int i = 0; i < 8; ++i)
		{
			for (int j = 0; j < 8; ++j)
			{
				tiles[i][j].render(window);
				for (const auto& p : activePieces)
				{
					p->renderPiece(window);
				}
			}
		}
		string turnstr;

		if (currentTurn == WHITE) turnstr = "White's turn";
		else turnstr = "Black's turn";

		sf::Text tx(tnr, turnstr, 75);
		
		tx.setPosition(sf::Vector2f(750.0f, 350.0f));
		window.draw(tx);

		window.display();
	}
}



//find easier way to place tilse
void Board::placePiecesDefault()
{
	//iterator
	int pieceNum = 0;

	activePieces.reserve(32);
	//place all pawns

	//PAWNS
	for (pieceNum; pieceNum < 8; ++pieceNum)
	{
		activePieces.push_back(std::make_unique<Pawn>(WHITE, sf::Vector2i(pieceNum, 6)));
		tiles[6][pieceNum].piece = activePieces[pieceNum].get();
	}
	for (int i = 0; i < 8; ++pieceNum, ++i)
	{
		activePieces.push_back(std::make_unique<Pawn>(BLACK, sf::Vector2i(i, 1)));
		tiles[1][i].piece = activePieces[pieceNum].get();
	}

	//white queen (emma frost)
	activePieces.push_back(std::make_unique<Queen>(WHITE, sf::Vector2i(4, 7)));
	tiles[7][4].piece = activePieces[pieceNum++].get();
	//black queen
	activePieces.push_back(std::make_unique<Queen>(BLACK, sf::Vector2i(4, 0)));
	tiles[0][4].piece = activePieces[pieceNum++].get();
	
	//white knights
	activePieces.push_back(std::make_unique<Knight>(WHITE, sf::Vector2i(1, 7)));
	tiles[7][1].piece = activePieces[pieceNum++].get();
	activePieces.push_back(std::make_unique<Knight>(WHITE, sf::Vector2i(6, 7)));
	tiles[7][6].piece = activePieces[pieceNum++].get();
	//black knights
	activePieces.push_back(std::make_unique<Knight>(BLACK, sf::Vector2i(1, 0)));
	tiles[0][1].piece = activePieces[pieceNum++].get();
	activePieces.push_back(std::make_unique<Knight>(BLACK, sf::Vector2i(6, 0)));
	tiles[0][6].piece = activePieces[pieceNum++].get();
	
	//white bishops
	activePieces.push_back(std::make_unique<Bishop>(WHITE, sf::Vector2i(2, 7)));
	tiles[7][2].piece = activePieces[pieceNum++].get();
	activePieces.push_back(std::make_unique<Bishop>(WHITE, sf::Vector2i(5, 7)));
	tiles[7][5].piece = activePieces[pieceNum++].get();
	//black bishops
	activePieces.push_back(std::make_unique<Bishop>(BLACK, sf::Vector2i(2, 0)));
	tiles[0][2].piece = activePieces[pieceNum++].get();
	activePieces.push_back(std::make_unique<Bishop>(BLACK, sf::Vector2i(5, 0)));
	tiles[0][5].piece = activePieces[pieceNum++].get();

	//white rooks
	activePieces.push_back(std::make_unique<Rook>(WHITE, sf::Vector2i(7, 7)));
	tiles[7][7].piece = activePieces[pieceNum++].get();
	activePieces.push_back(std::make_unique<Rook>(WHITE, sf::Vector2i(0, 7)));
	tiles[7][0].piece = activePieces[pieceNum++].get();
	//black rooks
	activePieces.push_back(std::make_unique<Rook>(BLACK, sf::Vector2i(7, 0)));
	tiles[0][7].piece = activePieces[pieceNum++].get();
	activePieces.push_back(std::make_unique<Rook>(BLACK, sf::Vector2i(0, 0)));
	tiles[0][0].piece = activePieces[pieceNum++].get();

	//white king
	activePieces.push_back(std::make_unique<King>(WHITE, sf::Vector2i(3, 7)));
	tiles[7][3].piece = activePieces[pieceNum++].get();
	//black king
	activePieces.push_back(std::make_unique<King>(BLACK, sf::Vector2i(3, 0)));
	tiles[0][3].piece = activePieces[pieceNum++].get();

}

//MOVE PIECE

void Board::movePiece(Tile* from, Tile* to)
{
	Piece* piece = from->piece;

	if (to->piece != nullptr)
	{
		for (auto p = activePieces.begin(); p != activePieces.end(); ++p)
		{
			if (p->get() == to->piece)
			{
				activePieces.erase(p);
				cout << "X takes X " << endl;
				break;
			}
		}
	}
	else 
	{
		cout << "X piece to " << letters[to->col] << to->row + 1 << endl;
	}
	
	//move piece
	to->piece = piece;
	from->piece = nullptr;

	//update piece sprite
	piece->setLocation(sf::Vector2i(to->col, to->row));

	
}

//mark all tiles as !movable
void Board::clearMovables()
{
	for (int i = 0; i < 8; ++i)
	{
		for (int j = 0; j < 8; ++j)
		{
			tiles[i][j].setMovable(false);
		}
	}
}

//set movable tiles based on selection
void Board::markMovables(const std::vector<sf::Vector2i>& moves)
{
	for (const auto& move : moves)
	{
		int row = move.y;
		int col = move.x;

		if (row >= 0 && row < 8 && col >= 0 && col < 8)
		{
			tiles[row][col].setMovable(true);			
		}
	}
}

//tile selection logic
//could maybe be made cleaner?
void Board::selectTile(int row, int col)
{
	Tile* clickedTile = &tiles[row][col];

	// Clicked the currently selected tile again -> deselect everything
	if (selectedTile == clickedTile)
	{
		selectedTile->deselect();
		selectedTile = nullptr;
		clearMovables();
		return;
	}

	//nothing selected
	if (selectedTile == nullptr)
	{
		//cant select empty tile
		if (clickedTile->piece == nullptr)
			return;

		//cant select piece when not your turn
		if (clickedTile->piece->getTeam() != currentTurn)
			return;

		selectedTile = clickedTile;
		selectedTile->select();

		//mark all possible move coordinates
		auto moves = selectedTile->piece->getPossibleMoves(tiles);
		markMovables(moves);
		return;
	}

	//a piece is selected
	if (clickedTile->isMovable())
	{
		//move the piece
		movePiece(selectedTile, clickedTile);

		//clean
		selectedTile->deselect();
		selectedTile = nullptr;
		clearMovables();

		//switch turns
		switchTurn();
		return;
	}

	//clicked somewhere that isnt valid
	//if its another piece belonging to current player
	//select that piece instead.
	if (clickedTile->piece != nullptr &&
		clickedTile->piece->getTeam() == currentTurn)
	{
		selectedTile->deselect();
		clearMovables();

		selectedTile = clickedTile;
		selectedTile->select();

		auto moves = selectedTile->piece->getPossibleMoves(tiles);
		markMovables(moves);
		return;
	}

	//otherwise clean
	selectedTile->deselect();
	selectedTile = nullptr;
	clearMovables();
}

void Board::handleInput()
{
	while (const std::optional event = window.pollEvent())
	{
		if (event->is <sf::Event::Closed>())
		{
			window.close();
		}

		if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
		{
			if (mousePressed->button == sf::Mouse::Button::Left)
			{
				int mouseX = mousePressed->position.x;
				int mouseY = mousePressed->position.y;

				int col = (mouseX - 60) / 80;
				int row = (mouseY - 60) / 80;

				if (row >= 0 && row < 8 && col >= 0 && col < 8)
				{
					selectTile(row, col);
					
				}
			}
		}
	}
}


Team Board::getCurrentTurn() const
{
	return currentTurn;
}

void Board::switchTurn()
{
	currentTurn = (currentTurn == WHITE) ? BLACK : WHITE;
}
