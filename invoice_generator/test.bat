@echo off
echo ===== TEST 1: Existing Customer Invoice =====
echo.
echo Running: Select existing customer (ID=1), purchase Laptop x2 and Mouse x1
echo.
(
echo 1
echo 1
echo 1
echo 2
echo 2
echo 1
echo 0
) | invoice_generator.exe
echo.
echo.
echo ===== TEST 2: New Customer Invoice =====
echo.
echo Running: Add new customer "Alice Wilson", purchase Monitor x1 and Keyboard x2
echo.
(
echo 2
echo Alice Wilson
echo 4
echo 1
echo 3
echo 2
echo 0
) | invoice_generator.exe
echo.
echo.
echo ===== Verify CSV Update =====
echo.
echo Updated customers.csv:
type customers.csv
