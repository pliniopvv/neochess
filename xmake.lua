add_rules("mode.debug", "mode.release")

add_requires("raylib")
add_requires("imgui", {configs = {docking = true}})

target("neochess")
    set_kind("binary")
    add_files("src/*.cpp", "github/rlImGui/rlImGui.cpp")

    add_headerfiles("include/*.hpp")
    add_includedirs("include")

    add_includedirs("github/rlImGui")
    add_includedirs("github/ecs.hpp/headers")
    add_packages("raylib", "imgui")