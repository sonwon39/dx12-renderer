# CMake 가 GEN_DIR 에 만든 .sln 을 루트에 복사하면서, 프로젝트 경로를
# GEN_DIR 기준으로 고쳐 쓴다.
# 사용: cmake -D GEN_DIR=Intermediate/ProjectFiles -D SLN=dx12_renderer.sln -P cmake/RootSolution.cmake

if(NOT GEN_DIR OR NOT SLN)
    message(FATAL_ERROR "GEN_DIR 와 SLN 을 -D 로 넘겨야 한다")
endif()

file(READ "${GEN_DIR}/${SLN}" sln)

# "app.vcxproj"  ->  "Intermediate\ProjectFiles\app.vcxproj"
file(TO_NATIVE_PATH "${GEN_DIR}/" prefix)
string(REGEX REPLACE "\"([^\"]+\\.vcxproj)\"" "\"@PREFIX@\\1\"" sln "${sln}")
string(REPLACE "@PREFIX@" "${prefix}" sln "${sln}")

# 내용이 같으면 다시 쓰지 않는다 (VS 가 열려 있을 때 "솔루션이 외부에서 수정됨" 방지)
if(EXISTS "${SLN}")
    file(READ "${SLN}" old)
    if(old STREQUAL sln)
        return()
    endif()
endif()

file(WRITE "${SLN}" "${sln}")
message(STATUS "Root solution: ${SLN} -> ${prefix}")
