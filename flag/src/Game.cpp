#include "Game.h"


Game::Game()
{
	
}

sf::RenderWindow Game::CreateWindow(unsigned int height, unsigned int width, const char* title)
{
	sf::RenderWindow window(sf::VideoMode(sf::Vector2u(height, width)), title);
	return window;
}

Board Game::DrawBoard()
{
	sf::Vector2f topLeft = { -200.f,  100.f };
	sf::Vector2f topRight = { 200.f,  100.f };
	sf::Vector2f bottomRight = { 200.f, -100.f };
	sf::Vector2f bottomLeft = { -200.f, -100.f };

	sf::Vector2f midTop = { 0.f,  100.f };
	sf::Vector2f midRight = { 200.f,   0.f };
	sf::Vector2f midBottom = { 0.f, -100.f };
	sf::Vector2f midLeft = { -200.f,   0.f };
	sf::Vector2f center = { 0.f, 0.f };
	sf::VertexArray m_Triangles(sf::PrimitiveType::Triangles, 24);

	
	// Triangle 1: Top-left
	m_Triangles[0].position = topLeft;
	m_Triangles[1].position = midTop;
	m_Triangles[2].position = center;

	// Triangle 2: Top-right
	m_Triangles[3].position = topRight;
	m_Triangles[4].position = midRight;
	m_Triangles[5].position = center;

	// Triangle 3: Bottom-right
	m_Triangles[6].position = bottomRight;
	m_Triangles[7].position = midBottom;
	m_Triangles[8].position = center;

	// Triangle 4: Bottom-left
	m_Triangles[9].position = bottomLeft;
	m_Triangles[10].position = midLeft;
	m_Triangles[11].position = center;

	// Triangle 5: Top-left to mid-left
	m_Triangles[12].position = topLeft;
	m_Triangles[13].position = midLeft;
	m_Triangles[14].position = center;

	// Triangle 6: Top-right to mid-top
	m_Triangles[15].position = topRight;
	m_Triangles[16].position = midTop;
	m_Triangles[17].position = center;

	// Triangle 7: Bottom-right to mid-right
	m_Triangles[18].position = bottomRight;
	m_Triangles[19].position = midRight;
	m_Triangles[20].position = center;

	// Triangle 8: Bottom-left to mid-bottom
	m_Triangles[21].position = bottomLeft;
	m_Triangles[22].position = midBottom;
	m_Triangles[23].position = center;

	SetColor(0, 24, m_Triangles, sf::Color::White);
	
	sf::VertexArray border = IntersectBoard();

	return Board{ m_Triangles,border };

}

void Game::SetColor(int begin, int end,sf::VertexArray& triangle,sf::Color color)
{
	for (int i = begin; i < end; i++)
	{
		triangle[i].color = color;
	}
}

sf::VertexArray Game::IntersectBoard()
{
	sf::Vector2f CenterTolT = { -200.f, -100.f };
	sf::Vector2f rBtoCenter = { 200,100 };
	sf::Vector2f lBtoCenter = { -200,100 };
	sf::Vector2f rTtoCenter = { 200,-100 };

	sf::Vector2f midTop = { 0.f,  100.f };
	sf::Vector2f midRight = { 200.f,   0.f };
	sf::Vector2f midBottom = { 0.f, -100.f };
	sf::Vector2f midLeft = { -200.f,   0.f };

	sf::VertexArray border(sf::PrimitiveType::LineStrip, 10);

	border[0].position = rTtoCenter;
	border[1].position = lBtoCenter;
	border[2].position = rBtoCenter;
	border[3].position = CenterTolT;
	
	border[4].position = midLeft;
	border[5].position = midRight;
	border[9].position = midBottom;
	border[7].position = midTop;
	for (int i = 0; i < border.getVertexCount(); ++i)
	{
		border[i].color = sf::Color::Black;
	}
	return border;
}


void Game::Play()
{
	sf::RenderWindow window = CreateWindow(500, 500, "FLAG GAME");
	sf::Transform transform;
	 
	transform.translate(sf::Vector2f(window.getSize().x / 2.0f, window.getSize().y / 2.0f));

	
	Board gameboard = DrawBoard();
	
	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}
		}
		
		window.draw(gameboard._Triangle,transform);
		window.draw(gameboard._Border,transform);
		window.display();
	}
} 
  