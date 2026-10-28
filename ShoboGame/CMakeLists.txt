cmake_minimum_required(VERSION 3.16)
project(ShoboGame)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 3 COMPONENTS Graphics Window System Audio REQUIRED)

set(MYSQL_INCLUDE_DIR "C:/Program Files/MySQL/MySQL Server 8.0/include")
set(MYSQL_LIB "C:/Program Files/MySQL/MySQL Server 8.0/lib/libmysql.lib")

add_executable(ShoboGame 
    main.cpp 
    src/Player.cpp 
    src/Character.cpp 
    src/Trap.cpp 
    src/StageLoader.cpp
    src/Ground.cpp
    src/SaveManager.cpp
    src/DatabaseManager.cpp
    src/Goal.cpp
    src/FallGround.cpp
    src/NomalEnemy.cpp
    src/Particle.cpp
    src/ParticleManager.cpp
    src/SpikeTrap.cpp
)

target_link_libraries(ShoboGame SFML::Graphics SFML::Window SFML::System SFML::Audio ${MYSQL_LIB})

target_include_directories(ShoboGame
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${MYSQL_INCLUDE_DIR}
)