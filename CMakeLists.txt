cmake_minimum_required(VERSION 4.4)
project(SymGame VERSION 0.0.1 LANGUAGES C)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-modules/ProjectBasicConfig.cmake)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-modules/CompilerOptions.cmake)
add_compile_options("-fno-strict-aliasing")
add_compile_options(
        $<$<CONFIG:Debug>:-O0>
        $<$<CONFIG:Debug>:-g3>
#        $<$<CONFIG:Debug>:-Wno-unused-function>
#        $<$<CONFIG:Debug>:-Wno-unused-parameter>
        $<$<CONFIG:Debug>:-Wno-unused-variable>
        $<$<CONFIG:Debug>:-Wno-unused-const-variable>
)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-modules/GenerateGrammar.cmake)
generate_grammar(GRAMMARS
    "SymGame.xnf:Sentence:$,Sentence"
)
find_package(extstd REQUIRED)
include_directories(${extstd_INCLUDE_DIRS})
find_package(Aldas REQUIRED)
include_directories(${Aldas_INCLUDE_DIRS})
find_package(LMP REQUIRED)
include_directories(${LMP_INCLUDE_DIRS})

file(GLOB_RECURSE ${PROJECT_NAME}_SRC RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
        kernel/*.c kernel/*.h grammar/*.c grammar/*.h)
add_library(${PROJECT_NAME} SHARED ${${PROJECT_NAME}_SRC})
target_link_libraries(${PROJECT_NAME} PRIVATE extstd::extstd Aldas::Aldas)
target_compile_definitions(${PROJECT_NAME} PRIVATE "_SHARED_LIB_" $<$<BOOL:${ENABLE_TEST_COV}>:_TEST_LOCAL_API_>)
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include> $<INSTALL_INTERFACE:include>)
target_include_directories(${PROJECT_NAME} PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/grammar>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/kernel>)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-modules/InstallCLibrary.cmake)
setup_c_library_install(${PROJECT_NAME})

if(ENABLE_TEST_COV)
    enable_testing()
endif()
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-modules/SetupCTesting.cmake)
setup_c_testing(${PROJECT_NAME} PREFIX ${TARGET_PREFIX} DEPENDENCIES extstd::extstd Aldas::Aldas)
target_include_directories(${PROJECT_NAME}_debug PRIVATE grammar kernel)
