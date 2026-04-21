cmake_minimum_required(VERSION 3.10)
project(Asteroids)

set(CMAKE_CXX_STANDARD 11)

configure_file(images/background.jpg images/background.jpg COPYONLY)
configure_file(images/fire_blue.png images/fire_blue.png COPYONLY)
configure_file(images/fire_red.png images/fire_red.png COPYONLY)
configure_file(images/rock.png images/rock.png COPYONLY)
configure_file(images/rock_small.png images/rock_small.png COPYONLY)
configure_file(images/spaceship.png images/spaceship.png COPYONLY)
configure_file(images/explosions/type_B.png images/explosions/type_B.png COPYONLY)
configure_file(images/explosions/type_C.png images/explosions/type_C.png COPYONLY)
configure_file(images/UFO.png images/UFO.png COPYONLY)
configure_file(sounds/zapsplat_horror_swell.ogg sounds/zapsplat_horror_swell.ogg COPYONLY)
configure_file(sounds/skyclad_sound_bullet_wizz_by_sharp_rapid_whine_bass_165.ogg sounds/skyclad_sound_bullet_wizz_by_sharp_rapid_whine_bass_165.ogg COPYONLY)
configure_file(sounds/Blastwave_FX_BankSafeExplosion_HV.37.ogg sounds/Blastwave_FX_BankSafeExplosion_HV.37.ogg COPYONLY)
configure_file(fonts/Transcorner.ttf fonts/Transcorner.ttf COPYONLY)

#file(COPY images DESTINATION images)

# Define sources and executable
set(EXECUTABLE_NAME "Asteroids")

add_executable(${EXECUTABLE_NAME} main.cpp
        Animation.h
        Animation.cpp
        Entity.cpp
        Entity.h
        asteroid.cpp
        asteroid.h
        UFO.cpp
        UFO.h
        bullet.cpp
        bullet.h
        player.cpp
        player.h)

# Detect and add SFML
set(CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake_modules" ${CMAKE_MODULE_PATH})
#Find any version 2.X of SFML
#See the FindSFML.cmake file for additional details and instructions
find_package(SFML 2 REQUIRED network audio graphics window system)
if(SFML_FOUND)
    include_directories(${SFML_INCLUDE_DIR})
    target_link_libraries(${EXECUTABLE_NAME} ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})
endif()