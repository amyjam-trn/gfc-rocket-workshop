#include "stdafx.h"
#include "Rocket.h"

CRocket::CRocket(float x, float y, char *pFileBitmap, Uint32 time) 
	: CSprite(x, y, pFileBitmap, time)
{
	SetDirection(90);
	Reset();
}

CRocket::CRocket(float x, float y, char *pFileBitmap, CColor colorKey, Uint32 time) 
	: CSprite(x, y, pFileBitmap, colorKey, time)
{
	SetDirection(90);
	Reset();
}

CRocket::~CRocket(void)
{
}

void CRocket::OnUpdate(Uint32 time, Uint32 deltaTime)
{
	////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////
	// THIS IS WHERE YOU ARE SUPPOSED TO INSERT YOUR CODE!!!
	SetFuel(GetFuel() - abs(GetThrust()) / 20); // burn fuel
	mass = GetMass() + (GetFuel() * massPF); // mass of rocket + fuel

	//distances to earth + moon centre squared
	r_E_sq = (GetX() - c_earth) * (GetX() - c_earth);
	r_M_sq = (GetX() - c_moon) * (GetX() - c_moon);

	// gravity towards earth and moon
	grav_moon = mass * GM_moon / (r_M_sq);
	grav_earth = mass * GM_earth / (r_E_sq);
	
	thrustNum = GetThrust() * thrustMult;//thrust force
	netForce = grav_moon - grav_earth + (thrustNum); //net force
	if (GetX() < 125 && netForce<0) // prevent rocket from going *into* the earth and moon, while thrust < gravity, but retains thrust calculation
	{
		SetX(125);
		netForce = 0;
	}
	else if (GetX() > 720 && netForce>0)
	{
		SetX(720);
		netForce = 0;
	}
	Accelerate(netForce / mass, 0); //accelerate
	//displayValue = GetXVelocity(); //used for debugging - this variable is accessed by MyGame.cpp

	// 10. Update the rocket's position.
	//     I'm nice - did this part for you:
	CSprite::OnUpdate(time, deltaTime);

	// set rotation depending on the thrust
	if (GetThrust() > 0) SetRotation(90);
	if (GetThrust() < 0) SetRotation(-90);

	// landing tweaks
	if (IsLandedOnEarth() && GetXVelocity() <= 0 || IsLandedOnMoon() && GetXVelocity() >= 0)// changed GetSpeed to GetXVelocity
	{
		if (landingSpeed == 0)			// if just landed:
		{
			landingSpeed = GetSpeed();	// register the landing speed
			SetThrust(0);				// switch off the engines
		}
		SetSpeed(0);					// reset speed and position
		SetX(IsLandedOnEarth() ? 125.f : 720.f);
	}
	else
		landingSpeed = 0;				// we are in outer space!
}
