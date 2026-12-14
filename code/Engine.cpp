#include "Engine.h"

Engine::Engine()
{
	Vector2f resolution;
	resolution.x = VideoMode::getDesktopMode().width;
	resolution.y = VideoMode::getDesktopMode().height;

	m_Window.create(VideoMode(resolution.x, resolution.y), "Particles");


}
void Engine::run()
{
	// Construct a local clock object 
	Clock clock;
	// Construct a local particle 
	cout << "Starting Particle unit tests..." << endl;
	Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
	p.unitTests();
	cout << "Unit tests complete.Starting engine..." << endl;

	while (m_Window.isOpen())
	{
		// Restart the clock
		Time dt = clock.restart();
		// Convert the clock time to seconds
		float dtAsSeconds = dt.asSeconds();
		// Call input
		input();
		// Call update
		update(dtAsSeconds);
		// Call draw
		draw();
	}

}

void Engine::input()
{
	Event event;
	while (m_Window.pollEvent(event))
	{
		if (event.type == sf::Event::Closed) m_Window.close();

		if (event.type == sf::Event::MouseButtonPressed)
		{
			if (event.mouseButton.button == sf::Mouse::Left)
			{
				for (int i = 0; i < 5; i++)
				{
					Vector2i position = Mouse::getPosition(m_Window);
					int numPoints = rand() % (50 - 25 + 1) + 25;
					Particle p(m_Window, numPoints, position);
					m_particles.push_back(p);
				}
			}
			if (event.type == Event::KeyPressed)
			{
				// Handle the player quitting
				if (Keyboard::isKeyPressed(Keyboard::Escape))
				{
					m_Window.close();
				}
			}
		}
	}
}

void Engine::update(float dtAsSeconds)
{
	for (int i = 0; i < m_particles.size();)
	{
		if (m_particles.at(i).getTTL() > 0.0)
		{
			m_particles.at(i).update(dtAsSeconds);
			i++;
		}
		else {
			m_particles.erase(m_particles.begin() + i);
		}
	}
}

void Engine::draw()
{
	m_Window.clear(Color::Black);
	for (int i = 0; i < m_particles.size(); i++)
	{
		m_Window.draw(m_particles.at(i));
	}
	m_Window.display();
}