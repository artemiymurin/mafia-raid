#!/usr/bin/env python
import os
import sys

env = SConscript("godot-cpp/SConstruct", {"api_version": "4.8"})

env.Append(CPPPATH=["src/"])

sources = (
    Glob("src/*.cpp")
    + Glob("src/core/*.cpp")
    + Glob("src/combat/*.cpp")
    + Glob("src/world/*.cpp")
)

if env["platform"] == "macos":
    library = env.SharedLibrary(
        "project/bin/libmafia_raid.{}.{}.framework/libmafia_raid.{}.{}".format(
            env["platform"], env["target"], env["platform"], env["target"]
        ),
        source=sources,
    )
else:
    library = env.SharedLibrary(
        "project/bin/libmafia_raid{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
        source=sources,
    )

# Генерация compile_commands.json для автокомплита clangd в VS Code
env.Tool("compilation_db")
compiledb = env.CompilationDatabase("compile_commands.json")

Default(library, compiledb)