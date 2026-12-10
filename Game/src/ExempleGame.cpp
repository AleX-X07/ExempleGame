#include "ExempleGame.h"

#include <iostream>

#include <IMGUI/imgui.h>
#include <IMGUI/imgui-SFML.h>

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
		obj1->GetTransform().m_position = { 100,-500 };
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

	// Camera
	{
		auto* camera = m_scene->AddObject("Camera");
		auto cam = camera->AddComponent<ez::components::graphics::Camera>();

		sf::Vector2f size(GetWindow().getSize());
		auto target = m_scene->GetObject("Obj");

		cam->SetCamera(size);
		cam->SetTarget(target);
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

	// Wall
	{
		auto* wall = m_scene->AddObject("Wall");

		wall->SetOrder(1);

		wall->GetTransform().m_scale = { 100,100 };
		wall->GetTransform().m_position = {100.f,100.f};

		// Creating Components
		// Render
		auto render = wall->AddComponent<ez::components::graphics::Renderer>();
		render->SetTexture("../Assets/Debug/red_block.png");

		// BoxCollider
		auto collider = wall->AddComponent<ez::components::physics::BoxCollider2D>();
		collider->isStatic = false;
		collider->Mass = 10.f;
		collider->Restitution = 0.5f;
	}
	
	// Ground
	{
		auto ground = m_scene->AddObject("Wall");
		
		ground->SetOrder(1);
		
		ground->GetTransform().m_position = { -winSize.x,winSize.y };
		ground->GetTransform().m_scale = { winSize.x * 4,100.f };
		
		auto render = ground->AddComponent<ez::components::graphics::Renderer>();
		render->SetTexture("../Assets/Debug/red_block.png");
		
		auto collider = ground->AddComponent<ez::components::physics::BoxCollider2D>();
		collider->isStatic = true;
		collider->debug = true;
		collider->Restitution = 0.f;
		collider->Mass = 0.f;
	}
}

void ExempleGame::Update(float dt, systeme::Systeme& m_systeme)
{
	Game::Update(dt,m_systeme);
}

void ExempleGame::Render(sf::RenderWindow& m_window)
{
	Game::Render(m_window);
}
