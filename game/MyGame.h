#pragma once

#include "Rocket.h"

class CMyGame : public CGame
{
	//New variables/sprites
	int displaySpeed; // used to allow directional display of speed
	float mass_rocket = 120, fuel_total=0, fuel_average=0; // fuel total + average updated after each round trip
	float health = 10; // number of asteroid impacts until death
	int trips=0; // number of round trips
	bool trip_moon=false, asteroidCrash=false; //used to record round trips and new failure state
	int	n_asteroids = 0; // number of asteroids
	
	vector<float> argument = {}; //keeps track of asteroid initial positions
	CSpriteList asteroidList, explosionList; //asteroid + explosion sprites
	float period = 7000, amplitude = 200; //asteroid sinusoidal motion
	float sinusoidal = 2 * M_PI / period; // angular frequency of asteroid motion

	// Randomized Positions of the Stars
	static const int NUM_START = 300;
	CVector m_stars[NUM_START];

	// only three sprites
	CSprite m_theEarth, m_theMoon;
	CRocket m_theRocket;

public:
	CMyGame(void);
	~CMyGame(void);

	// Per-Frame Callback Funtions (must be implemented!)
	virtual void OnUpdate();
	virtual void OnDraw(CGraphics* g);

	// Game Life Cycle
	virtual void OnInitialize();
	virtual void OnDisplayMenu();
	virtual void OnStartGame();
	virtual void OnGameOver();
	virtual void OnTerminate();

	// Keyboard Event Handlers
	virtual void OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode);
	virtual void OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode);

	// Mouse Events Handlers
	virtual void OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle);
	virtual void OnLButtonDown(Uint16 x,Uint16 y);
	virtual void OnLButtonUp(Uint16 x,Uint16 y);
	virtual void OnRButtonDown(Uint16 x,Uint16 y);
	virtual void OnRButtonUp(Uint16 x,Uint16 y);
	virtual void OnMButtonDown(Uint16 x,Uint16 y);
	virtual void OnMButtonUp(Uint16 x,Uint16 y);
};
