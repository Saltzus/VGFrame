-- Libraries ------

add_requires("miniaudio")
add_requires("glad 2.0.8", {configs = {api = "gl:compatibility=3.3;vulkan=1.3", loader = true}})

add_requireconfs("**.python", {override = true, system = false, configs = {openssl = true}})
add_requireconfs("**.openssl", {override = true, system = false, version = "1.x"})

add_requires("glm")
add_requires("glfw")
add_requires("tinygltf 2.9.7")
add_requires("volk")
add_requires("freetype")
add_requires("nlohmann_json")
add_requires("box3d")
add_requires("whereami 2024.08.26")
add_requires("rmlui")

add_requires("slang v2026.16", {system = false})
add_requires("imgui 1.92.9", {configs = {glfw = true, opengl3 = true, vulkan = true, volk = true}})

-- ----------------

add_rules("mode.debug", "mode.release", "mode.releasedbg")
set_languages("c++20")

add_cxxflags("-frtti", {tools = {"gcc", "clang"}})

-- Options --------

option("examples")
    set_default(false)
    set_description("Build examples")

-- Includes -------

includes("VGF")

if has_config("examples") then
    includes("Examples/*/xmake.lua")
end
