cmake_minimum_required(VERSION 3.21)
project(dx12_renderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 실행 파일 출력 위치: build/Debug/app.exe, build/Release/app.exe
# $<CONFIG> 를 직접 넣어야 VS(다중 구성)와 Ninja(단일 구성) 모두 같은 경로가 된다.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/$<CONFIG>")

add_executable(app
    sources/main.cpp
    sources/App.cpp
    sources/App.h
)

target_link_libraries(app PRIVATE
    user32
    d3d12
    dxgi
    dxguid
)

if(MSVC)
    # /W4    : 경고 수준을 올린다.
    target_compile_options(app PRIVATE /utf-8 /W4)
endif()

# .sln 으로 생성해서 열었을 때 F5 가 app 을 실행하도록
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT app)

# F5 디버깅 시 작업 디렉터리를 프로젝트 루트로 (셰이더, 애셋을 루트 기준 상대 경로로 읽기 위해)
set_property(TARGET app PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")

# Solution Explorer 정리: ALL_BUILD, ZERO_CHECK 를 CMakePredefinedTargets 폴더로 치운다
set_property(GLOBAL PROPERTY USE_FOLDERS ON)
