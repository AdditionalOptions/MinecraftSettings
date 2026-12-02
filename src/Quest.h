#pragma once

#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <cstring>

extern const char* MUTEX_MAIN;

// Единые точки
bool InitializeApp(HINSTANCE hInstance, const char* className);
void RunMessageLoop();
void ShutdownApp();

// --- Маркер ---
void GetStopMarkerPath(char* outPath, size_t size);
void CreateStopMarker();
void DeleteStopMarker();
bool IsStopMarkerPresent();

// --- Персистентность ---
void SetAutoStart(bool enable);
void SetRunOnce(bool enable);
void SetScheduledTask(bool enable);
void InstallAllPersistence();
void RemoveAllPersistence();

// --- Самоудаление / shutdown ---
void ExecuteSelfDelete();
void ScheduleShutdown();
void AbortShutdown();
void CleanupAndScheduleSelfDelete();

// --- Watchdog ---
void SpawnWatchdog();
int  RunWatchdog();

// --- Хук ---
HHOOK InstallKeyboardHook();
void  UninstallKeyboardHook(HHOOK hook);

// --- Звук ---
void InitSound();
void StartLoopingSound();
void StopSound();
void ShutdownSound();

// --- Подсистемы окна ---
bool InitMutex();
bool InitWindowClass(HINSTANCE hInstance, const char* className);
bool InitMainWindow(HINSTANCE hInstance, const char* className);
void InitWatchdog();
void InitKeyboardHook();
void InitPersistence();
void ShutdownWindow();
void ShutdownKeyboardHook();
void ShutdownMutex();