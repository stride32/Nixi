add_rules("mode.debug", "mode.release")

add_requires("boost", {
    configs = {
        asio = true
    }
})

target("nixi-v1")
    set_kind("binary")
    set_languages("c++26")

    add_files("src/**.cpp")
    add_includedirs("src")

    add_packages("boost")