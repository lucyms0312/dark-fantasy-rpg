cmake_minimum_required(VERSION 3.16)
project(DarkFantasyRPG VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include/backend)
include_directories(include/frontend)

# Find packages
find_package(PkgConfig REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glfw3 QUIET)
find_package(glm QUIET)

# Try to find SDL2 for frontend graphics
pkg_check_modules(SDL2 QUIET sdl2)
pkg_check_modules(SDL2_IMAGE QUIET SDL2_image)
pkg_check_modules(SDL2_TTF QUIET SDL2_ttf)
pkg_check_modules(GLEW QUIET glew)

# Backend executable (terminal-based debugging)
set(BACKEND_SOURCES
    src/backend/main_backend.cpp
    src/backend/game_engine.cpp
    src/backend/player.cpp
    src/backend/enemy.cpp
    src/backend/world.cpp
    src/backend/combat_system.cpp
    src/backend/debug_console.cpp
)

add_executable(dark-fantasy-rpg-backend ${BACKEND_SOURCES})

# Frontend executable (graphics-based)
if(SDL2_FOUND)
    set(FRONTEND_SOURCES
        src/frontend/main_frontend.cpp
        src/frontend/renderer.cpp
        src/frontend/input_handler.cpp
        src/frontend/ui_manager.cpp
        src/frontend/texture_manager.cpp
        src/frontend/game_state.cpp
        src/frontend/first_person_renderer.cpp
        src/frontend/main_menu.cpp
        src/frontend/wave_manager.cpp
        src/frontend/camera.cpp
        src/frontend/renderer3d.cpp
        # Backend sources needed for game logic
        src/backend/game_engine.cpp
        src/backend/player.cpp
        src/backend/enemy.cpp
        src/backend/world.cpp
        src/backend/combat_system.cpp
        src/backend/debug_console.cpp
    )
    
    add_executable(dark-fantasy-rpg-frontend ${FRONTEND_SOURCES})
    
    target_link_libraries(dark-fantasy-rpg-frontend 
        ${SDL2_LIBRARIES} 
        ${SDL2_IMAGE_LIBRARIES} 
        ${SDL2_TTF_LIBRARIES}
        ${OPENGL_LIBRARIES}
        ${GLEW_LIBRARIES}
        GL
        GLEW
    )
    
    target_include_directories(dark-fantasy-rpg-frontend PRIVATE 
        ${SDL2_INCLUDE_DIRS} 
        ${SDL2_IMAGE_INCLUDE_DIRS} 
        ${SDL2_TTF_INCLUDE_DIRS}
        ${GLEW_INCLUDE_DIRS}
        /usr/include/GL
    )
    
    target_compile_options(dark-fantasy-rpg-frontend PRIVATE ${SDL2_CFLAGS_OTHER})
    
    message(STATUS "SDL2 found - Frontend will be built with graphics support")
else()
    message(WARNING "SDL2 not found - Frontend will not be built. Install SDL2 development libraries.")
endif()

# Compiler flags
target_compile_options(dark-fantasy-rpg-backend PRIVATE 
    -Wall -Wextra -g -O2
)

if(SDL2_FOUND)
    target_compile_options(dark-fantasy-rpg-frontend PRIVATE 
        -Wall -Wextra -g -O2
    )
endif()

# Custom targets
add_custom_target(run-backend
    COMMAND dark-fantasy-rpg-backend
    DEPENDS dark-fantasy-rpg-backend
    WORKING_DIRECTORY ${CMAKE_PROJECT_DIR}
)

if(SDL2_FOUND)
    add_custom_target(run-frontend
        COMMAND dark-fantasy-rpg-frontend
        DEPENDS dark-fantasy-rpg-frontend
        WORKING_DIRECTORY ${CMAKE_PROJECT_DIR}
    )
endif()
