#include "stdafx.h"
#include "MyGame.h"


CMyGame::CMyGame(void) :
	m_theEarth(-47, 300, "earth.gif", 0),
	m_theMoon(830, 300, "moon.gif", 0),
	m_theRocket(125, 300, "rocket.bmp", CColor::Blue(), 0)
{
}

CMyGame::~CMyGame(void)
{
	// TODO: add destruction code here
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	long t = GetTime();
	m_theRocket.Update(t);
	for (CSprite* explosion : explosionList)
	{
		explosion->Update(t);
	}
	int i = 0; //used to access argument[i] for asteroid intial positions, reset to 0 on each update
	for (CSprite* asteroid : asteroidList)
	{
		asteroid->Update(t);
		asteroid->SetY(300+150* sin(sinusoidal*t + argument[i])); //asteroid sinusoidal motion
		if (asteroid->HitTest(&m_theRocket)) //collision detection
		{
			m_theRocket.SetHealth(m_theRocket.GetHealth()-1);
			CSprite* explosion = new CSprite(asteroid->GetX(), asteroid->GetY(), 0, 0, GetTime());
			explosion->AddImage("explosion.bmp", "explode", 5, 5, 0, 0, 4, 4, CColor::Black());
			explosion->SetAnimation("explode", 25);
			explosion->Die(1000);
			explosionList.push_back(explosion);
			asteroid->Delete();
			argument[i] = 500; //"flag" arguments for deleted asteroids
		}
		i++;
	}
	if (trips != 0) // prevent divide-by-zero error
	{
		fuel_average = fuel_total / trips;
	}
	else
		fuel_average = fuel_total;

	for (int j = 0; j < argument.size(); j++) //delete flagged arguments
	{
		if (argument[j] == 500)
		{
			argument.erase(argument.begin() + j);
		}
	}
	asteroidList.delete_if(deleted);
	explosionList.delete_if(deleted);
	if (m_theRocket.IsLandedOnEarth() || m_theRocket.IsLandedOnMoon())
		if (m_theRocket.IsCrashed())
			GameOver();
	if (m_theRocket.GetHealth() <1)
	{
		asteroidCrash = true; //flags game state for use in drawing failure text
		m_theRocket.SetSpeed(0); //explosion stays in one place
		asteroidList.delete_all();
		explosionList.delete_all();
		GameOver();
	}
}

#pragma warning (disable:4996)
void CMyGame::OnDraw(CGraphics* g)
{
	// draw the stars
	for (int i = 0; i < NUM_START; i++)
	{
		Sint16 r = 1 + rand() * 2 / RAND_MAX;
		g->FillOval(CRectangle((Sint16)m_stars[i].m_x-r, 80 + (Sint16)m_stars[i].m_y-r, r+r, r+r), CColor::White());
	}
	for (CSprite* asteroid : asteroidList)
	{
		asteroid->Draw(g);
	}
	for (CSprite* explosion : explosionList)
	{
		explosion->Draw(g);
	}

	// draw the sprites
	m_theEarth.Draw(g);
	m_theMoon.Draw(g);
	m_theRocket.Draw(g);
	
	*g << font(14);

	// show speed - changed to XVelocity
	CColor clr = abs(m_theRocket.GetSpeed()) > 100.0 ? CColor::Red() : CColor::Green();
	*g << color(clr) << xy(405, 55) << "velocity: " << (int)(m_theRocket.GetXVelocity()/10);
	g->DrawLine(CVector(400, 55), CVector(400, 65), clr);
	g->DrawLine(CVector(400, 55), CVector(400 + 0.4f * m_theRocket.GetXVelocity(), 55.f), clr);

	// show thrust
	*g << color(CColor::Yellow()) << xy(405, 30) << "thrust: " << (int)m_theRocket.GetThrust();
	g->DrawLine(CVector(400, 30), CVector(400, 40), CColor::Yellow());
	g->DrawLine(CVector(400, 30), CVector(400 + 40.f * m_theRocket.GetThrust(), 30.f), CColor::Yellow());

	// show fuel
	*g << color(CColor::Blue()) << xy(405, 5) << "fuel: " << (int)(m_theRocket.GetFuel());
	g->DrawLine(CVector(400, 5), CVector(400, 15), CColor::Blue());
	g->DrawLine(CVector(400, 5), CVector(400 + 4.f * m_theRocket.GetFuel(), 5.f), CColor::Blue());

	
	if (m_theRocket.displayValue != 0)//only used for debugging
	{
		*g << color(CColor::Red()) << xy(405, 105) << "Extra: " << m_theRocket.displayValue; // display extra info
	}
	*g << color(CColor::White()) << xy(405, 80) << "Number of round trips: " << trips; //display number of trips made
	*g << color(CColor::Magenta()) << xy(405, 105) << "Total fuel used: " << fuel_total; //display amount of fuel used
	*g << color(CColor::Cyan()) << xy(405, 130) << "Average fuel used per round trip: " << fuel_average; //display average fuel use
	*g << color(CColor::Red()) << xy(405, 155) << "Health: " << m_theRocket.GetHealth(); //display rocket health

	// show landing/crashing information
	int landingSpeed = (int)abs(m_theRocket.GetLandingSpeed()/10);
	if (m_theRocket.IsLandedOnEarth() || m_theRocket.IsLandedOnMoon())
	{
		*g << color(CColor::White()) << bottom << row(2) << down;
		if (m_theRocket.IsLandedOnEarth() && landingSpeed == 0)
			*g << "Use LEFT and RIGHT arrows to accelerate the rocket";
		else if (m_theRocket.IsLandedOnEarth())
			if (m_theRocket.IsCrashed()) 
				*g << "CRASHED ON EARTH";
			else
			{
				*g << "LANDED ON EARTH - REFUELED!";
				fuel_total = fuel_total + 100 - m_theRocket.GetFuel();
				m_theRocket.SetFuel(100); // you can refuel on Earth
				if (trip_moon == true) //if you last landed on the moon
				{
					trips++; //increase number of trips
					trip_moon = false;
					n_asteroids++; //add 1 asteroid
					StartGame(); //activate more asteroids
				}
			}
		else
			if (m_theRocket.IsCrashed()) 
				*g << "CRASHED ON THE MOON";
			else
			{
				*g << "LANDED ON THE MOON";
				if (trip_moon == false) //if you last landed on earth
				{
					trip_moon = true;
				}
			}
		
		if (landingSpeed != 0)
			*g << endl << "Speed at the Surface = " << landingSpeed;
		if (m_theRocket.IsCrashed())
			*g << endl << "PRESS F2 TO PLAY AGAIN";
	}
	if (asteroidCrash == true) // new failure print-out
	{
		*g << color(CColor::White()) << bottom << row(2) << down;
		m_theRocket.SetThrust(0);
		*g << endl << "CRASHED INTO AN ASTEROID";
		*g << endl << "PRESS F2 TO PLAY AGAIN";
	}
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	m_theRocket.SetHealth(health); //rocket has health now
	// create stars
	for (int i = 0; i < NUM_START; i++)
		m_stars[i] = CVector((float)(800 * rand() / RAND_MAX), (float)(520 * rand() / RAND_MAX));

	m_theRocket.LoadImage("rocket.bmp", "rocket", CColor::Blue());
	m_theRocket.LoadImage("fire.gif", "fire");
}

// called at the start of a new game - display menu here
void CMyGame::OnDisplayMenu()
{
	// reset the rocket and start the game
	m_theRocket.SetPosition(125, 300);
	m_theRocket.SetRotation(90);
	m_theRocket.Reset();
	m_theRocket.SetImage("rocket");
	StartGame();
}

// called when Game Mode entered
void CMyGame::OnStartGame() 
{
	//notably, does NOT reset number of trips, or total/average fuel calculations
	argument.clear();
	asteroidList.delete_all();
	for (int i = 0; i < n_asteroids; i++)
	{
		//asteroids positioned at regular intervals, and will never overlap with rocket's rest positions on Earth/Moon
		float x = 145+m_theRocket.GetHeight()/2 + (((555-m_theRocket.GetHeight()) / (n_asteroids + 1)) * (i + 1));
		argument.push_back(DEG2RAD(rand()%360)); //initial phase of asteroid
		float y = 300 + (amplitude * cos(argument[i])); //intial y-pos of asateroid
		CSprite* asteroid = new CSprite(x, y, "asteroid.bmp", CColor::Black(), GetTime());
		asteroidList.push_back(asteroid);
	}
}

// called when Game is Over
void CMyGame::OnGameOver()
{
	m_theRocket.SetImage("fire");
}

// one time termination code
void CMyGame::OnTerminate()
{
}

/////////////////////////////////////////////////////
// Keyboard Event Handlers

void CMyGame::OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode)
{
	if (sym == SDLK_F4 && (mod & (KMOD_LALT | KMOD_RALT)))
		StopGame();
	if (sym == SDLK_SPACE)
		PauseGame();
	if (sym == SDLK_F2)
	{
		trips = 0; //reset all parameters to initialisation values
		n_asteroids = 0;
		fuel_total = 0;
		argument.clear();
		explosionList.delete_all();
		asteroidList.delete_all();
		asteroidCrash = false;
		trip_moon = false;
		m_theRocket.SetHealth(health);
		NewGame();
	}

	if (IsGameOver())
		return;
	if (sym == SDLK_LEFT)
		m_theRocket.SetThrust(m_theRocket.GetThrust() - 1);
	if (sym == SDLK_RIGHT)
		m_theRocket.SetThrust(m_theRocket.GetThrust() + 1);
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{
}

void CMyGame::OnLButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnLButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonUp(Uint16 x,Uint16 y)
{
}
