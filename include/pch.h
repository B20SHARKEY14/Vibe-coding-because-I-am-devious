#pragma once

#include <Windows.h>
#include <windowsx.h>

// C++ headers
#include <string>
#include <memory>
#include <vector>
#include <functional>
#include <unordered_map>

// WinRT headers
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>

#ifdef NDEBUG
#pragma comment(lib, "windowsapp.lib")
#else
#pragma comment(lib, "windowsapp.lib")
#endif
