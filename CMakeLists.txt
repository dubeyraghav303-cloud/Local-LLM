cmake_minimum_required(VERSION 3.14)

project(CodeWriter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Qt Dependencies (Standard QML setup)
find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2 Network Sql)

# 2. Llama.cpp (The AI Engine)
set(LLAMA_BUILD_COMMON ON)
add_subdirectory(vendor/llama.cpp)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 3. Source Files (NOTE: DatabaseManager is REMOVED)
set(SOURCE_FILES
    src/main.cpp
    src/backend/LlmWrapper.cpp
    src/backend/LlmWorker.cpp
    src/app_engine.cpp
    src/ui/SyntaxHighlighter.cpp
    resources.qrc
)

set(HEADER_FILES
    src/backend/LlmWrapper.h
    src/backend/LlmWorker.h
    src/app_engine.h
    src/ui/SyntaxHighlighter.h
)

add_executable(CodeWriter ${SOURCE_FILES} ${HEADER_FILES})

# 4. Linking
target_link_libraries(CodeWriter
    PRIVATE
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Network
    Qt6::Sql
    llama
)

# 5. Mac Bundle
if(APPLE)
    set_target_properties(CodeWriter PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "CodeWriter"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.raghav.codewriter"
    )
endif()