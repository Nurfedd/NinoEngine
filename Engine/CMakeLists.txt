file(GLOB MODULES
    CONFIGURE_DEPENDS
    LIST_DIRECTORIES true
    "*"
)

foreach(MODULE ${MODULES})
    if(IS_DIRECTORY ${MODULE} AND EXISTS "${MODULE}/CMakeLists.txt")
        add_subdirectory(${MODULE})
    endif()
endforeach()