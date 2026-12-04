#include "VGFTime.h"


namespace VGF
{
	bool Timer::Tick(double deltaTime)
	{
		accumulated += deltaTime;
		if (accumulated >= interval)
		{
			accumulated -= interval;
			return true;
		}

		return false;
	}

	void Time::UpdateDeltatime()
	{
		auto current_frame = std::chrono::high_resolution_clock::now();
		_deltaTime = std::chrono::duration<double>(current_frame - _lastFrame).count();
		_lastFrame = current_frame;
	}
}
