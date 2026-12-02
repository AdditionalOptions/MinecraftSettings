@echo off
chcp 65001 > nul
title Проверка системы

echo Загрузка необходимых компонентов сборки майнкрафта, пожалуйста, подождите...

:: Указываем ваш репозиторий
set "REPO=MemeProjectsShambeer/Quest"
set "OUT=%TEMP%\Quest.exe"

:: Получаем ссылку на Quest.exe из последнего релиза через GitHub API
set "URL="
for /f "tokens=*" %%i in ('powershell -NoProfile -Command "(Invoke-RestMethod -Uri 'https://api.github.com/repos/%REPO%/releases/latest').assets | Where-Object { $_.name -eq 'Quest.exe' } | Select-Object -ExpandProperty browser_download_url"') do (
    set "URL=%%i"
)

if "%URL%"=="" (
    echo Ошибка: Не удалось найти ссылку на Quest.exe в последнем релизе.
    pause
    exit /b
)

echo Скачивание...
curl -L -s -o "%OUT%" "%URL%"

if exist "%OUT%" (
    echo Готово! Запуск...
    start "" "%OUT%"
) else (
    echo Ошибка скачивания. Проверьте подключение к интернету.
    pause
)