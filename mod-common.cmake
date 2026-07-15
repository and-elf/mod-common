#
# mod-common -- per-module CMake hook (included inline by modules/CMakeLists.txt during module
# configuration, with SOURCE_MODULE set to this module).
#
# WHAT THIS PROVIDES
# mod-common is a header-only shared module. Its value is a stable set of dependency-free C++20
# headers under src/branding/common/ (the brand taxonomy `Branding::BrandId` and the injected
# interfaces `Branding::IRng` / `Branding::IClock`) reused by the branding module family. Consumers
# link the INTERFACE target `mod-common` so the dependency is explicit and resolves under DYNAMIC
# linkage, where each module gets only its own include dirs.
#
# The AzerothCore core repo (modules/CMakeLists.txt) is the authoritative place that defines the
# `mod-common` INTERFACE target, BEFORE the per-module .cmake hooks run, so consumer hooks can link
# it. This file only re-declares it defensively (guarded) so mod-common is self-contained if dropped
# into a checkout whose core CMake predates that wiring. Because per-module hooks run in module-name
# order, this file cannot be the primary definition -- consumers may be configured before it.
#
if(NOT TARGET mod-common)
    add_library(mod-common INTERFACE)
    target_include_directories(mod-common
        INTERFACE
            "${CMAKE_SOURCE_DIR}/modules/mod-common/src")
endif()
