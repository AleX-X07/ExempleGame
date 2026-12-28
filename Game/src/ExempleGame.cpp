#include "ExempleGame.h"

#include <iostream>

#include <imgui.h>
#include <imgui-SFML.h>

#include <ez/rendering/DrawRequest.h>

#include <ez/components/graphics/renderer.h>
#include <ez/components/graphics/camera.h>

#include <ez/components/physics/2D/BoxCollider2D.h>

#include <components/behaviour/movement.h>

#include <maths/maths.h>

ExempleGame::ExempleGame(sf::RenderWindow& window) : Game(window)
{
}

ExempleGame::~ExempleGame()
{
}

void ExempleGame::Init()
{
	// Window size
	auto winSize = sf::Vector2f(GetWindow().getSize());
	
	// First Scene TestZone
	AddScene("Test");

	// Creating Object
	auto* m_scene = GetScene("Test");

	// Character
	{
		auto* obj1 = m_scene->AddObject("Obj");
		obj1->GetTransform().m_position = { 500,500 };
		obj1->GetTransform().m_scale = { 100,100 };
		obj1->SetOrder(10);

		// Creating Components
		// Render
		auto render = obj1->AddComponent<ez::components::graphics::Renderer>();
		render->SetTexture("../Assets/Debug/red_block.png");

		// Movement
		auto movement = obj1->AddComponent<Movement>(300.f);
		movement->SetInput(sf::Keyboard::Key::Z, sf::Keyboard::Key::Q, sf::Keyboard::Key::S, sf::Keyboard::Key::D);

		// BoxCollider
		auto collider = obj1->AddComponent<ez::components::physics::BoxCollider2D>();
		collider->isStatic = false;
		collider->Mass = 10.f;
		collider->Restitution = 0.5f;
	}

	// Background
	{
		auto* back = m_scene->AddObject("Back");
		back->SetOrder(0);

		auto winSize = sf::Vector2f(GetWindow().getSize());
		back->GetTransform().m_scale = { winSize.x,winSize.y };
		back->GetTransform().m_position = winSize / 2.f;

		// Creating Components
		// Render
		auto render = back->AddComponent<ez::components::graphics::Renderer>();
		render->SetTexture("../Assets/Debug/map.png");
	}
	
	// Test maths
	
	maths::TQuat<float> quat = {1 , 2, 3, 4};
	maths::TQuat<float> quat2 = {5 , 6, 7, 8};
	
	auto res = quat * quat2;
	auto res2 = quat2 * quat;
	
	std::cout << "Premier résultat : " << res << std::endl;
	std::cout << "Deuxième résultat : " << res2 << std::endl;
	
}

void ExempleGame::Update(float dt, systeme::Systeme& m_systeme)
{
	Game::Update(dt,m_systeme);
}

void ExempleGame::Render(sf::RenderWindow& m_window)
{
	Game::Render(m_window);
}
