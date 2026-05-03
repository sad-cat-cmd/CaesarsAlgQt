cmake_minimum_required(VERSION 3.14)

project(CaesarsAlgorithmWithTableCrypt LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)

add_executable(CaesarsAlgorithmWithTableCrypt
  main.cpp
  parserargscmd.cpp
  parserargscmd.h
  legacyparser.h legacyparser.cpp
  filework.cpp
  filework.h
  encryptionalgorithm.h encryptionalgorithm.cpp
)
target_link_libraries(CaesarsAlgorithmWithTableCrypt Qt${QT_VERSION_MAJOR}::Core)

include(GNUInstallDirs)
install(TARGETS CaesarsAlgorithmWithTableCrypt
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
