cmake_minimum_required(VERSION 3.19)
project(TicTacToeGUI LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(TicTacToeGUI
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    Board.cpp
    Board.h
    Player.cpp
    Player.h
    HumanPlayer.cpp
    HumanPlayer.h
    ComputerPlayer.cpp
    ComputerPlayer.h
    Strategy.h
    RandomStrategy.cpp
    RandomStrategy.h
    MediumStrategy.cpp
    MediumStrategy.h
    MinimaxStrategy.cpp
    MinimaxStrategy.h
    Game.cpp
    Game.h
)

target_link_libraries(TicTacToeGUI
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS TicTacToeGUI
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET TicTacToeGUI
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})