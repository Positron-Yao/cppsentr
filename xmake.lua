add_rules("mode.debug", "mode.release")

target("sentr")
    set_kind("binary")
    add_files("src/*.cpp")

