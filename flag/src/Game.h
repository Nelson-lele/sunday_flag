#pragma once
#include <SFML/Graphics.hpp>


struct Board
{
	sf::VertexArray _Triangle;
	sf::VertexArray _Border;
};


class Game
{
private:

	sf::RenderWindow CreateWindow(unsigned int height, unsigned int width, const char* title);
	Board DrawBoard();
	void SetColor(int begin, int end,sf::VertexArray& triangle,sf::Color color);
	void SetBorderColor();
	sf::VertexArray IntersectBoard();
public:
	Game();
	void Play();
};


