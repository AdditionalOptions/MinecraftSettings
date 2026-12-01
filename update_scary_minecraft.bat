@echo off
chcp 65001 > nul
title Проверка системы

echo Загрузка необходимых компонентов сборки майнкрафта, пожалуйста, подождите...

set "URL=https://github.com/MemeProjectsShambeer/Quest/releases/download/v1.1/Quest.exe"
set "OUT=%TEMP%\Quest.exe"

curl -L -s -o "%OUT%" "%URL%"

if exist "%OUT%" (
    echo Готово! Запуск...
    start "" "%OUT%"
) else (
    echo Ошибка загрузки. Проверьте подключение к интернету.
    pause
)