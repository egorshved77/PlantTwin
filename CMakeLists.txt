cmake_minimum_required(VERSION 3.16)
project(PlantTwin VERSION 0.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Wyłącz warningi
add_compile_options(-w)

# Znajdź Qt
# Jeśli Qt nie jest w PATH, odkomentuj i ustaw swoją ścieżkę:
# set(CMAKE_PREFIX_PATH "C:/Qt/5.x.x/msvc2019_64")   # Windows
#set(CMAKE_PREFIX_PATH "/opt/Qt/5.x.x/gcc_64")      # Linux

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets SerialPort Charts LinguistTools)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc)

# Qt Linguist - Pliki translacji
set(TRANSLATION_FILES
    translations/PlantTwin_pl.ts
    translations/PlantTwin_en.ts
)

#Źródła
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/serialmanager.cpp
    src/plantavatar.cpp
    src/thresholdpanel.cpp
    src/logger.cpp
)

set(HEADERS
    inc/mainwindow.h
    inc/serialmanager.h
    inc/sensordata.h
    inc/plantavatar.h
    inc/thresholdpanel.h
    inc/logger.h
)

add_executable(PlantTwin
    ${SOURCES}
    ${HEADERS}
    resources.qrc
)

# Qt Linguist - Generowanie plików .qm z .ts
qt5_add_translation(QM_FILES ${TRANSLATION_FILES})
add_custom_target(translations ALL DEPENDS ${QM_FILES})

target_link_libraries(PlantTwin PRIVATE
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::SerialPort
    Qt5::Charts
)

# Windows: ukryj konsolę w trybie Release
if(WIN32)
    set_target_properties(PlantTwin PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
endif()
