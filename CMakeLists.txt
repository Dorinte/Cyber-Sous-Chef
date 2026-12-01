cmake_minimum_required(VERSION 3.19)
project(QtTest LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup()

file(GLOB OPERATION_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/operations/*.cpp"
)

qt_add_executable(QtTest
    MACOSX_BUNDLE
    src/main.cpp
    src/ui/mainwindow.cpp
    src/ui/mainwindow.h
    src/ui/mainwindow.ui
    src/ui/dragableobject.cpp
    src/ui/DragableObject.h
    ${OPERATION_SOURCES}



)

qt_add_resources(QtTest "images"
    PREFIX "/new/Icons"
    FILES Icons/Operators_Icon.png
          Icons/plussign.jpg
          Icons/plussign1.jpg
)

target_link_libraries(QtTest
    PRIVATE
        Qt::Core
        Qt::Widgets
)
target_link_libraries(QtTest PRIVATE Qt6::Quick)

install(TARGETS QtTest
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET QtTest
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
