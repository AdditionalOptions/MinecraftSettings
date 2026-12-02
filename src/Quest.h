#pragma once

#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <cstring>

// --- прототипы ---
void SetAutoStart(bool enable);
DWORD GetRemainingRuns();
void SetRemainingRuns(DWORD count);
void CleanupAndScheduleSelfDelete();
void ExecuteSelfDelete();
void ScheduleShutdown();
void AbortShutdown();

void SpawnWatchdog();
int  RunWatchdog();

// Общий мьютекс
extern const char* MUTEX_MAIN;