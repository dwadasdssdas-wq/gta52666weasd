@echo off
echo Downloading ImGui...

:: Скачивание ImGui
powershell -Command "Invoke-WebRequest -Uri 'https://github.com/ocornut/imgui/archive/refs/heads/master.zip' -OutFile 'imgui.zip'"

:: Распаковка
powershell -Command "Expand-Archive -Path 'imgui.zip' -DestinationPath 'lib\' -Force"

:: Копирование файлов
xcopy "lib\imgui-master\*.cpp" "lib\imgui\" /Y
xcopy "lib\imgui-master\*.h" "lib\imgui\" /Y
xcopy "lib\imgui-master\backends\imgui_impl_win32.*" "lib\imgui\" /Y
xcopy "lib\imgui-master\backends\imgui_impl_dx11.*" "lib\imgui\" /Y

:: Очистка
del imgui.zip
rmdir /S /Q "lib\imgui-master"

echo ImGui downloaded successfully!
pause