#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>


class Piece;

class Tile
{
public:
    int row;
    int col;

    Tile();
    Tile(const sf::Color& color, const int row, const int col);

    void render(sf::RenderWindow& window);
    void setPosition(const sf::Vector2f& pos);
	void updateHoverState(const sf::RenderWindow& window);

    void select();
    void deselect();

    bool isSelected() const;

	Piece* piece = nullptr;

    void setMovable(bool isMovable)
    {
		movable = isMovable;
	}

    bool isMovable() const
    {
        return movable;
    }
    sf::Color color;
private:
    static constexpr int tileSize = 80;
    static constexpr int boardSize = 8;

    
    sf::Color hoverColor = sf::Color(150, 150, 150);
    sf::Color movableColor = sf::Color(0, 255, 0);

    sf::RectangleShape square;
    
    bool hovered = false;
	bool selected = false;
    bool movable = false;
};