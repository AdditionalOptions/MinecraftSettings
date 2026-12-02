#include "Watchdog.h"

static const char* MAIN_EXE_NAME = "Quest.exe";
static const char* MUTEX_WATCHDOG = "Global\\StarostaPrank_Watchdog";
static const DWORD RESTART_DELAY = 1000;

extern const char* MUTEX_MAIN;

// --- маркер «не перезапускать» ---
static void GetStopMarkerPath(char* outPath, size_t size) {
    char tmp[MAX_PATH] = {};
    GetTempPathA(MAX_PATH, tmp);
    snprintf(outPath, size, "%sStarostaPrank_Stop.marker", tmp);
}

static bool IsStopMarkerPresent() {
    char markerPath[MAX_PATH] = {};
    GetStopMarkerPath(markerPath, sizeof(markerPath));
    DWORD attr = GetFileAttributesA(markerPath);
    return (attr != INVALID_FILE_ATTRIBUTES);
}

static void GetExeDir(char* outDir, size_t size) {
    char path[MAX_PATH] = {};
    GetModuleFileNameA(NULL, path, MAX_PATH);
    char* lastSlash = strrchr(path, '\\');
    if (lastSlash) {
        size_t len = (size_t)(lastSlash - path) + 1;
        if (len >= size) len = size - 1;
        memcpy(outDir, path, len);
        outDir[len] = '\0';
    }
    else {
        outDir[0] = '\0';
    }
}

static void BuildMainPath(char* outPath, size_t size) {
    char dir[MAX_PATH] = {};
    GetExeDir(dir, sizeof(dir));
    snprintf(outPath, size, "%s%s", dir, MAIN_EXE_NAME);
}

void SpawnWatchdog() {
    HANDLE hMtx = OpenMutexA(SYNCHRONIZE, FALSE, MUTEX_WATCHDOG);
    if (hMtx) {
        CloseHandle(hMtx);
        return;
    }

    char selfPath[MAX_PATH] = {};
    GetModuleFileNameA(NULL, selfPath, MAX_PATH);

    char cmd[MAX_PATH + 32] = {};
    snprintf(cmd, sizeof(cmd), "\"%s\" --watchdog", selfPath);

    STARTUPINFOA si = { sizeof(si) };
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;

    PROCESS_INFORMATION pi = {};
    if (CreateProcessA(NULL, cmd, NULL, NULL, FALSE,
        CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

int RunWatchdog() {
    HANDLE hMtxSelf = CreateMutexA(NULL, FALSE, MUTEX_WATCHDOG);
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (hMtxSelf) CloseHandle(hMtxSelf);
        return 0;
    }

    char mainPath[MAX_PATH] = {};
    BuildMainPath(mainPath, sizeof(mainPath));

    for (;;) {
        // Если пользователь нажал «Да» — маркер уже стоит, выходим сразу
        if (IsStopMarkerPresent()) break;

        HANDLE hMainMtx = NULL;
        while (!hMainMtx) {
            if (IsStopMarkerPresent()) {
                if (hMtxSelf) CloseHandle(hMtxSelf);
                return 0;
            }
            hMainMtx = OpenMutexA(SYNCHRONIZE, FALSE, MUTEX_MAIN);
            if (!hMainMtx) Sleep(500);
        }

        WaitForSingleObject(hMainMtx, INFINITE);
        CloseHandle(hMainMtx);
        hMainMtx = NULL;

        Sleep(RESTART_DELAY);

        // Снова проверяем маркер — не нажали ли «Да» за это время
        if (IsStopMarkerPresent()) break;

        HANDLE hCheck = OpenMutexA(SYNCHRONIZE, FALSE, MUTEX_MAIN);
        if (hCheck) {
            CloseHandle(hCheck);
            continue;
        }

        STARTUPINFOA si = { sizeof(si) };
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_SHOWNORMAL;

        PROCESS_INFORMATION pi = {};
        if (!CreateProcessA(mainPath, NULL, NULL, NULL, FALSE,
            CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
            break;
        }
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }

    if (hMtxSelf) CloseHandle(hMtxSelf);
    return 0;
}