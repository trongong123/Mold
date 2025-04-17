#pragma once

#include <Windows.h>

struct QueryTimerDataStructure
{
	LARGE_INTEGER Freq, BeginTime, EndTime, CurTime;
	__int64 Elapsed;
	double DuringTime;
};

class CTimer
{
public:
	CTimer() { _start(); };
	~CTimer() {};
	
	void _start()
	{
		QueryPerformanceFrequency(&QueryTimer.Freq);
		QueryPerformanceCounter(&QueryTimer.BeginTime);
		QueryTimer.CurTime = QueryTimer.BeginTime;
	};
	
	void _stop();
	
	void _update()
	{
		QueryPerformanceCounter(&QueryTimer.EndTime);
	};
	
	void _reset()
	{
		QueryPerformanceCounter(&QueryTimer.CurTime);
	};
	
	double _get_executed_time()
	{
		_update();

		double dTime;
		QueryTimer.Elapsed = QueryTimer.EndTime.QuadPart - QueryTimer.CurTime.QuadPart;
		QueryTimer.DuringTime = (double)QueryTimer.Elapsed / (double)QueryTimer.Freq.QuadPart;
		dTime = (double)CLOCKS_PER_SEC * QueryTimer.DuringTime;
		QueryTimer.CurTime = QueryTimer.EndTime;
		
		return dTime;
	};

	double _get_executed_total_time()
	{
		_update();

		double dTime;
		QueryTimer.Elapsed = QueryTimer.EndTime.QuadPart - QueryTimer.BeginTime.QuadPart;
		QueryTimer.DuringTime = (double)QueryTimer.Elapsed / (double)QueryTimer.Freq.QuadPart;
		dTime = (double)CLOCKS_PER_SEC * QueryTimer.DuringTime;
		QueryTimer.CurTime = QueryTimer.EndTime;

		return dTime;
	};

	void _sleep(int delay)
	{
		double dTime = 0;
		do 
		{
			dTime += _get_executed_time();
			_usleep(100);
		} while (dTime<delay);
	};

	void _usleep(__int64 usec)
	{
		HANDLE timer;
		LARGE_INTEGER ft;
		
		ft.QuadPart = -(10*usec);

		timer = CreateWaitableTimer(NULL, TRUE, NULL);
		SetWaitableTimer(timer, &ft, 0, NULL, NULL, 0);
		WaitForSingleObject(timer, INFINITE);
		CloseHandle(timer);
	}

protected:
	QueryTimerDataStructure QueryTimer;
};