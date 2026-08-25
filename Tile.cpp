#include "Tile.h"
#include "Board.h"
#include <SFML/Graphics.hpp>
	

	Tile::Tile()
	{

	}

	Tile::Tile(const sf::Color& color, const int row, const int col) : square(sf::Vector2f(static_cast<float>(tileSize), static_cast<float>(tileSize)))
	{
		this->color = color;
		this->row = row;
		this->col = col;
		square.setFillColor(color);
		//this->board = &board;
	}

	void Tile::render(sf::RenderWindow& window)
	{
		square.setPosition(sf::Vector2f(static_cast<float>(col * tileSize) + 60, static_cast<float>(row * tileSize) + 60));
		
		updateHoverState(window);
		window.draw(Tile::square);
	}

	void Tile::updateHoverState(const sf::RenderWindow& window)
	{
		square.setFillColor(color);
		//position of mouse relative to game window
		sf::Vector2i mousePositionI = sf::Mouse::getPosition(window);
		sf::Vector2f mousePositionF(static_cast<float>(mousePositionI.x), static_cast<float>(mousePositionI.y));

		//is mouse over square?
		bool nowHovered = square.getGlobalBounds().contains(mousePositionF);
		
		//only uopdate on change to avoid unnecessary updates
		if (nowHovered != hovered && !movable)
		{
			hovered = nowHovered;
			//square.setFillColor(hovered ? hoverColor : color);
		}
		else if (movable)
		{
			square.setFillColor(sf::Color::Green);
		}
			
	}

	void Tile::select()
	{
		selected = true;
		//square.setFillColor(hoverColor);
	}

	void Tile::deselect()
	{
		selected = false;
		//square.setFillColor(color);
	}

	bool Tile::isSelected() const
	{
		return selected;
	}