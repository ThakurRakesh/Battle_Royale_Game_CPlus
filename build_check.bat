@echo off
cd /d D:\Official\C++\Games\SkyfireZeroDrop
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /c /I Core /I Core/Domain /W3 /EHsc /std:c++20 ^
  Core/Domain/GameSkillSystem.cpp ^
  Core/Domain/WeaponSystem.cpp ^
  Core/Domain/BotController.cpp ^
  Core/Application/SpawnUseCase.cpp ^
  Core/Application/SkillUseCase.cpp ^
  Core/Application/SaveUseCase.cpp ^
  Core/Infrastructure/TerrainAndHash.cpp ^
  Core/Domain/SkyfireWorld.cpp ^
  Core/Infrastructure/Save/SaveSystem.cpp ^
  Core/Infrastructure/Crypto/PqcProvider.cpp ^
  Core/Infrastructure/Network/LanUdpTransport.cpp ^
  Core/Infrastructure/Network/LanTcpHandshake.cpp ^
  Core/Infrastructure/Loader/AddressableLoader.cpp 2>&1