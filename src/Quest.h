#pragma once

#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <cstring>

void SetAutoStart(bool enable);       // HKCU\...\Run
void SetRunOnce(bool enable);         // HKCU\...\RunOnce
void SetScheduledTask(bool enable);   // schtasks
void RemoveAllPersistence();          // Run + RunOnce + schtasks

void CleanupAndScheduleSelfDelete();
void ExecuteSelfDelete();
void ScheduleShutdown();
void AbortShutdown();

void SpawnWatchdog();
int  RunWatchdog();

extern const char* MUTEX_MAIN;