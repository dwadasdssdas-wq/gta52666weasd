#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <d3d11.h>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>
#include <chrono>
#include <thread>

#include "imgui/imgui.h"
#include "imgui/imgui_impl_win32.h"
#include "imgui/imgui_impl_dx11.h"

#include "vector.h"
#include "math.h"
#include "config.h"