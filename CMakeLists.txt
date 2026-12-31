cmake_minimum_required(VERSION 3.19)
project(CyberSousChef LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup()

file(GLOB OPERATION_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/operations/*.cpp"
)

qt_add_executable(CyberSousChef
    WIN32
    MACOSX_BUNDLE
    src/main.cpp
    src/ui/mainwindow.cpp
    src/ui/mainwindow.h
    src/ui/mainwindow.ui
    src/ui/dragableobject.cpp
    src/ui/DragableObject.h
    ${OPERATION_SOURCES}
)

qt_add_resources(CyberSousChef "images"
    PREFIX "/new/Icons"
    FILES Icons/Operators_Icon.png
          Icons/plussign.jpg
          Icons/plussign1.jpg
)

target_include_directories(CyberSousChef PRIVATE src/ui)
target_link_libraries(CyberSousChef PRIVATE Qt6::Core Qt6::Widgets)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # look for the Qt libraries next to the bin folder after extracting the archive
    set_target_properties(CyberSousChef PROPERTIES INSTALL_RPATH "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}")
endif()

install(TARGETS CyberSousChef
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET CyberSousChef
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
