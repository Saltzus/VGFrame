target("VGF")
    set_kind("static")
    add_files("src/**/*.cpp")
    add_headerfiles("src/**/*.h")

    add_files("../Libraries/rmlUiBackend/**.cpp")
    add_headerfiles("../Libraries/rmlUiBackend/**.h")

    add_includedirs("src", "../Libraries/", {public = true})
    set_group("VGFrame")
    add_defines("VK_NO_PROTOTYPES", "IMGUI_IMPL_VULKAN_USE_VOLK", "GLFW_INCLUDE_NONE", {public = true})
    add_packages
    (
        "miniaudio",
        "glad",
        "glm",
        "glfw",
        "joltphysics",
        "imgui",
        "tinygltf",
        "volk",
        "vulkan-headers",
        "freetype",
        "nlohmann_json",
        "slang",
        "box3d",
        "whereami",
        "rmlui",
        {public = true}
    )
