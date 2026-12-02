cmake_minimum_required(VERSION 3.19)
project(PacketReplayer LANGUAGES CXX)

#Adding the ZMQ dependencies
include(FetchContent)

set(BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(BUILD_STATIC ON CACHE BOOL "" FORCE)
set(BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(WITH_PERF_TOOL OFF CACHE BOOL "" FORCE)
set(CPPZMQ_BUILD_TESTS OFF CACHE BOOL "" FORCE)

#if using MinGW then turn off IPC support as it's not supported :)
if(MINGW)
    set(ZMQ_HAVE_IPC OFF CACHE BOOL "" FORCE)
endif()

FetchContent_Declare(
    libzmq
    GIT_REPOSITORY https://github.com/zeromq/libzmq.git
    GIT_TAG v4.3.5
)

FetchContent_Declare(
    cppzmq
    GIT_REPOSITORY https://github.com/zeromq/cppzmq.git
    GIT_TAG v4.11.0
)

FetchContent_MakeAvailable(libzmq cppzmq)


#Qt Configuration
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(PacketReplayer
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    zmqmanager.h zmqmanager.cpp
    zmqworker.h zmqworker.cpp
    packet.h
    packetstore.h packetstore.cpp
    packettablemodel.h packettablemodel.cpp
)

target_link_libraries(PacketReplayer
    PRIVATE
        Qt::Core
        Qt::Widgets
        cppzmq-static
)

install(TARGETS PacketReplayer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET PacketReplayer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
