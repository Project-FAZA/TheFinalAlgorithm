#pragma once

class Cooldown
{
private:
	double maxCooldown;
	double currentCooldown;

	bool active; // if cooldown is on
public:
	Cooldown(double mC) : maxCooldown(mC), currentCooldown(0), active(false) {}

	void Activate()
	{
		active = true;
		currentCooldown = maxCooldown;
	}

	void Update(double dt)
	{
		if (active)
		{
			currentCooldown -= dt;
			if (currentCooldown < 0)
			{
				currentCooldown = 0;
				active = false;
			}
		}
	}

	bool Pending() const { return active; }
};