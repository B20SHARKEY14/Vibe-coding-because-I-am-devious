cmake_minimum_required(VERSION 3.20)
project(WinUIApp CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ========== OPTIMIZATION FLAGS ==========
# Enable Link Time Optimization (LTO) for Release builds
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported OUTPUT ipo_error)
if(ipo_supported AND CMAKE_BUILD_TYPE MATCHES Release)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
    message(STATUS "✓ Link-Time Optimization (LTO) enabled")
endif()

# Enable whole program optimization
if(MSVC)
    add_compile_options(/MP)  # Multi-processor compilation
    add_compile_options(/O2)  # Maximize speed optimization
    add_compile_options(/fp:precise)  # Precise floating-point
endif()

# Add source files - ALL .cpp files for complete project build
set(SOURCES
    src/main.cpp
    src/pch.cpp
    src/App.cpp
    src/MainWindow.cpp
    
    # Pages (7 pages + manager)
    src/Pages/PageManager.cpp
    src/Pages/WelcomePage.cpp
    src/Pages/LoginPage.cpp
    src/Pages/ErrorPage.cpp
    src/Pages/SuccessPage.cpp
    src/Pages/DashboardPage.cpp
    src/Pages/TwoFactorPage.cpp
    src/Pages/SettingsPage.cpp
    
    # Systems
    src/Animation/AnimationHelper.cpp
    src/Auth/UserManager.cpp
    src/Database/DatabaseManager.cpp
    src/Security/TOTPManager.cpp
)

# Create executable
add_executable(WinUIApp WIN32 ${SOURCES})

# Link Windows libraries
target_link_libraries(WinUIApp
    windowsapp
    shcore
)

# Include directories
target_include_directories(WinUIApp PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Set output directory
set_target_properties(WinUIApp PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
