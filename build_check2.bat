@echo off
cd /d D:\Official\C++\Games\SkyfireZeroDrop
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /c /I Core /I Core/Domain /I Presentation /W3 /EHsc /std:c++20 ^
  Core/Infrastructure/Telemetry/Telemetry.cpp ^
  Presentation/FTUEManager.cpp 2>&1
