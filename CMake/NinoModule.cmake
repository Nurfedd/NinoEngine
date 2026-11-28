function(nino_add_module MODULE_NAME)
    cmake_parse_arguments(
        MODULE
        "AUTO_SOURCES;EXPORT_ALL;HEADER_ONLY"
        ""
        "SOURCES;PUBLIC_DEPENDENCIES;PRIVATE_DEPENDENCIES;PUBLIC_INCLUDE_DIRECTORIES;PRIVATE_INCLUDE_DIRECTORIES;PUBLIC_COMPILE_DEFINITIONS;PRIVATE_COMPILE_DEFINITIONS"
        ${ARGN}
    )

    set(MODULE_TARGET "Nino.${MODULE_NAME}")
    string(TOUPPER "${MODULE_NAME}" MODULE_NAME_UPPER)

    if(MODULE_HEADER_ONLY)
        add_library(${MODULE_TARGET} INTERFACE)
        add_library(Nino::${MODULE_NAME} ALIAS ${MODULE_TARGET})

        target_compile_features(${MODULE_TARGET} INTERFACE cxx_std_20)

        target_include_directories(${MODULE_TARGET} INTERFACE
            ${CMAKE_CURRENT_SOURCE_DIR}/Public
            ${MODULE_PUBLIC_INCLUDE_DIRECTORIES}
        )

        target_compile_definitions(${MODULE_TARGET} INTERFACE
            ${MODULE_PUBLIC_COMPILE_DEFINITIONS}
        )

        target_link_libraries(${MODULE_TARGET} INTERFACE
            ${MODULE_PUBLIC_DEPENDENCIES}
        )

        return()
    endif()

    add_library(${MODULE_TARGET} SHARED)
    add_library(Nino::${MODULE_NAME} ALIAS ${MODULE_TARGET})

    if(MODULE_AUTO_SOURCES)
        file(GLOB_RECURSE AUTO_FOUND CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cpp"
        )
        list(APPEND MODULE_SOURCES ${AUTO_FOUND})
    endif()

    target_sources(${MODULE_TARGET} PRIVATE ${MODULE_SOURCES})

    target_compile_features(${MODULE_TARGET} PUBLIC cxx_std_20)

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
            NINO_${MODULE_NAME_UPPER}_EXPORTS
            ${MODULE_PRIVATE_COMPILE_DEFINITIONS}
    )

    target_link_libraries(${MODULE_TARGET}
        PUBLIC
            ${MODULE_PUBLIC_DEPENDENCIES}
        PRIVATE
            ${MODULE_PRIVATE_DEPENDENCIES}
    )

    if(MSVC)
        target_compile_options(${MODULE_TARGET} PUBLIC /wd4251)
    endif()

    if(MODULE_EXPORT_ALL)
        set_target_properties(${MODULE_TARGET} PROPERTIES
            WINDOWS_EXPORT_ALL_SYMBOLS ON)
    else()
        set_target_properties(${MODULE_TARGET} PROPERTIES
            CXX_VISIBILITY_PRESET hidden
            VISIBILITY_INLINES_HIDDEN ON)
    endif()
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

    add_custom_command(TARGET ${EXE_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E
            $<IF:$<BOOL:$<TARGET_RUNTIME_DLLS:${EXE_NAME}>>,copy_if_different,true>
            $<TARGET_RUNTIME_DLLS:${EXE_NAME}>
            $<TARGET_FILE_DIR:${EXE_NAME}>
        COMMAND_EXPAND_LISTS)
endfunction()