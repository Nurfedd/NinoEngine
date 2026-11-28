nino_add_module(RHI
    AUTO_SOURCES
    EXPORT_ALL
    PUBLIC_DEPENDENCIES
        Nino::Core

    PRIVATE_DEPENDENCIES
        Vulkan::Vulkan
        volk
        glfw

    PRIVATE_INCLUDE_DIRECTORIES
        ${Vulkan_INCLUDE_DIRS}

    PRIVATE_COMPILE_DEFINITIONS
        VK_NO_PROTOTYPES
        GLFW_INCLUDE_NONE
        VULKAN_STATIC_DEFINE
)
