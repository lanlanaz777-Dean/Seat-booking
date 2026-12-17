@echo off
setlocal
cd /d "%~dp0" || exit /b 1
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src\main.cpp src\Seat.cpp src\CinemaHall.cpp src\BookingSystem.cpp src\FileManager.cpp -o SeatBooking.exe
exit /b %errorlevel%
