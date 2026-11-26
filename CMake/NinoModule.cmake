function(nino_add_module MODULE_NAME)
    cmake_parse_arguments(
        MODULE
        "AUTO_SOURCES"
        ""
        "SOURCES;PUBLIC_DEPENDENCIES;PRIVATE_DEPENDENCIES;PUBLIC_INCLUDE_DIRECTORIES;PRIVATE_INCLUDE_DIRECTORIES;PUBLIC_COMPILE_DEFINITIONS;PRIVATE_COMPILE_DEFINITIONS"
        ${ARGN}
    )

    set(MODULE_TARGET "Nino.${MODULE_NAME}")

    add_library(${MODULE_TARGET} STATIC)

    add_library(
        Nino::${MODULE_NAME}
        ALIAS ${MODULE_TARGET}
    )

    if(MODULE_AUTO_SOURCES)
        file(GLOB_RECURSE MODULE_SOURCES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cpp"
        )
    endif()

    target_sources(${MODULE_TARGET}
        PRIVATE
            ${MODULE_SOURCES}
    )

    target_compile_features(${MODULE_TARGET}
        PUBLIC
            cxx_std_20
    )

    target_include_directories(${MODULE_TARGET}
        PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}/Public
            ${MODULE_PUBLIC_INCLUDE_DIRECTORIES}

        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/Private
            ${MODULE_PRIVATE_INCLUDE_DIRECTORIES}
    )

    target_compile_definitions(${MODULE_TARGET}
        PUBLIC
            ${MODULE_PUBLIC_COMPILE_DEFINITIONS}

        PRIVATE
            ${MODULE_PRIVATE_COMPILE_DEFINITIONS}
    )

    target_link_libraries(${MODULE_TARGET}
        PUBLIC
            ${MODULE_PUBLIC_DEPENDENCIES}

        PRIVATE
            ${MODULE_PRIVATE_DEPENDENCIES}
    )
endfunction()

function(nino_add_executable EXE_NAME)
    cmake_parse_arguments(EXE "AUTO_SOURCES" "" "SOURCES;DEPENDENCIES" ${ARGN})

    add_executable(${EXE_NAME})

    if(EXE_AUTO_SOURCES)
        file(GLOB_RECURSE AUTO_FOUND CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cpp")
        list(APPEND EXE_SOURCES ${AUTO_FOUND})
    endif()

    target_sources(${EXE_NAME} PRIVATE ${EXE_SOURCES})
    target_compile_features(${EXE_NAME} PRIVATE cxx_std_20)
    target_include_directories(${EXE_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Public
        ${CMAKE_CURRENT_SOURCE_DIR}/Private)
    target_link_libraries(${EXE_NAME} PRIVATE ${EXE_DEPENDENCIES})
endfunction()