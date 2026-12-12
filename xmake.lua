add_rules("mode.debug", "mode.release")

set_languages("cxx23")

add_requires("boost", {
    configs = {
        asio = true
    }
})

add_requires("nlohmann_json")

target("nixi-v1")
    set_kind("binary")

    add_files("src/**.cpp")
    add_includedirs("src")
    set_pcxxheader("src/pch.hpp")

    add_packages("boost", "nlohmann_json")
