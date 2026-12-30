get_filename_component(MODULE_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

file(GLOB SOURCE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")


foreach(CPP_FILE ${SOURCE_FILES})
    get_filename_component(BASENAME ${CPP_FILE} NAME_WE)

    # MoveSemantic_main1
    set(TARGET_NAME "${MODULE_NAME}_${BASENAME}")

    add_executable(${TARGET_NAME} ${CPP_FILE})
    add_demo_test(${TARGET_NAME})

    # This module is built as C++14 on purpose. Since C++17 the language itself
    # elides the copy of a returned temporary, so -fno-elide-constructors could
    # no longer show the copy constructor calls that main5 demonstrates.
    set_target_properties(${TARGET_NAME} PROPERTIES CXX_STANDARD 14)

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${TARGET_NAME} PRIVATE -fno-elide-constructors)
    elseif(MSVC)
        target_compile_options(${TARGET_NAME} PRIVATE /Od)
    endif()
endforeach()
