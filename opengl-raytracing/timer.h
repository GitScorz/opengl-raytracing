#pragma once
#include <chrono>

using namespace std::chrono;

class timer
{
public:
	timer()
	{
		m_start_timepoint = high_resolution_clock::now();
	}

	~timer()
	{
		stop();
	}

	double stop() const
	{
		auto end_timepoint = high_resolution_clock::now();
		
		auto start = time_point_cast<milliseconds>(m_start_timepoint).time_since_epoch().count();
		auto end = time_point_cast<milliseconds>(end_timepoint).time_since_epoch().count();

		long long duration = end - start;

		return static_cast<double>(duration);
	}

private:
	time_point<high_resolution_clock> m_start_timepoint;
};

