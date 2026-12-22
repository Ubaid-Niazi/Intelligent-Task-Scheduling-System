@echo off
cd /d "%~dp0"
if not exist exe mkdir exe
if not exist results mkdir results

set choice=%1
if not "%choice%"=="" goto dispatch

:menu
set choice=
cls
echo ===== TASK SCHEDULER PROJECT =====
echo 1. Test the three data structures
echo 2. Run the menu program
echo 3. Run the benchmark (takes a few minutes)
echo 4. Compile everything
echo 0. Exit
echo.
set /p choice=Choose: 

:dispatch
if "%choice%"=="1" goto test
if "%choice%"=="2" goto main
if "%choice%"=="3" goto bench
if "%choice%"=="4" goto all
if "%choice%"=="0" exit /b
goto menu

:test
g++ -std=c++17 -Iinclude src/Test.cpp -o exe\test
if errorlevel 1 goto failed
exe\test
pause
goto menu

:main
g++ -std=c++17 -O2 -Iinclude src/main.cpp -o exe\TaskScheduler
if errorlevel 1 goto failed
exe\TaskScheduler
pause
goto menu

:bench
g++ -std=c++17 -O2 -Iinclude src/benchmark.cpp -o exe\Benchmark
if errorlevel 1 goto failed
exe\Benchmark results\benchmark_results.csv
pause
goto menu

:all
g++ -std=c++17 -Iinclude src/Test.cpp -o exe\test
if errorlevel 1 goto failed
g++ -std=c++17 -O2 -Iinclude src/main.cpp -o exe\TaskScheduler
if errorlevel 1 goto failed
g++ -std=c++17 -O2 -Iinclude src/benchmark.cpp -o exe\Benchmark
if errorlevel 1 goto failed
echo.
echo All files compiled successfully.
pause
goto menu

:failed
echo.
echo COMPILE ERROR. Fix the code and try again.
pause
goto menu