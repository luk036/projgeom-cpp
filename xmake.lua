set_languages("c++20")
set_version("1.0.13")

-- Termux/Android: xmake may resolve system fmt/spdlog/abseil whose include
-- dir is $PREFIX/include. Added as `-isystem`, that dir shadows libc++'s
-- C wrappers (<string.h>, <math.h>, ...). Treat external package headers as
-- normal `-I` so the compiler keeps its own libc++ search order.
if os.getenv("PREFIX") then
    set_policy("package.include_external_headers", false)
end

-- MSVC has no gcov runtime, so only add the coverage mode where it can work.
if is_plat("windows") then
    add_rules("mode.debug", "mode.release")
else
    add_rules("mode.debug", "mode.release", "mode.coverage")
end

add_requires("fmt", "doctest", "nanobench", "spdlog")

-- ---------------------------------------------------------------------------
-- Options (mirror the CMake configuration)
-- ---------------------------------------------------------------------------
option("tests")
    set_default(true)
    set_showmenu(true)
    set_description("Build the doctest suite")

option("benchmarks")
    set_default(false)
    set_showmenu(true)
    set_description("Build the nanobench micro-benchmarks")

option("standalone")
    set_default(true)
    set_showmenu(true)
    set_description("Build the example executable")

option("native")
    set_default(false)
    set_showmenu(true)
    set_description("Tune release builds for the host CPU")

-- Coverage is gcov-based (GCC/Clang). MSVC has no gcov runtime, so warn instead
-- of silently pretending the build is instrumented.
if is_mode("coverage") and is_plat("windows") then
    print("warning: coverage mode requires GCC/Clang (gcov); MSVC builds will not be instrumented")
end

-- xmake scopes root-level target settings to the most recent option(), so the
-- settings shared by every target live here and are applied inside each target.
function project_settings()
    add_includedirs("include", "../fractions-cpp/include")

    -- Host-native tuning is opt-in: it makes binaries non-portable and builds
    -- non-reproducible, so it is off by default.
    if is_plat("linux") then
        add_syslinks("pthread")
        -- Termux/Android ships its libc++ headers under $PREFIX
        local prefix = os.getenv("PREFIX")
        if prefix then
            add_cxflags("-Wno-unused-command-line-argument", {force = true})
            add_sysincludedirs(prefix .. "/include/c++/v1", {public = true})
        end
        if is_mode("release") and has_config("native") then
            add_cxflags("-march=native", "-mtune=native", {force = true})
        end
    elseif is_plat("windows") then
        add_cxflags("/utf-8 /W4 /WX /wd4702", {force = true})
        if is_mode("release") and has_config("native") then
            add_cxflags("/arch:AVX2", {force = true})
        end
    end
end

-- ---------------------------------------------------------------------------
-- Library target
-- ---------------------------------------------------------------------------
target("ProjGeom")
    set_kind("static")
    add_files("source/*.cpp")
    add_packages("fmt", "spdlog")
    add_headerfiles("include/(projgeom/**.hpp)")
    add_includedirs("include", {public = true})
    add_rules("utils.install.cmake_importfiles")
    project_settings()

-- ---------------------------------------------------------------------------
-- Tests
-- ---------------------------------------------------------------------------
if has_config("tests") then
    target("test_projgeom")
        set_kind("binary")
        add_deps("ProjGeom")
        add_files("test/source/*.cpp")
        add_packages("fmt", "doctest", "spdlog")
        add_tests("default")
        project_settings()

        -- rapidcheck is optionally provided by a CMake build
        local rapidcheck_dir = path.join(os.projectdir(), "build", "_deps", "rapidcheck-src")
        local rapidcheck_lib_dir = path.join(os.projectdir(), "build", "_deps", "rapidcheck-build")
        if is_plat("windows") then
            rapidcheck_lib_dir = path.join(rapidcheck_lib_dir, "Release")
        end

        if os.isdir(rapidcheck_dir) and os.isdir(rapidcheck_lib_dir) then
            add_includedirs(path.join(rapidcheck_dir, "include"))
            add_linkdirs(rapidcheck_lib_dir)
            add_links("rapidcheck")
            add_defines("RAPIDCHECK_H")
        end
end

-- ---------------------------------------------------------------------------
-- Benchmarks: one target per bench/*.cpp, matching the CMake glob
-- ---------------------------------------------------------------------------
if has_config("benchmarks") then
    for _, bench_file in ipairs(os.files("bench/*.cpp")) do
        local bench_name = path.basename(bench_file)
        target(bench_name)
            set_kind("binary")
            add_files(bench_file)
            add_packages("nanobench", "fmt", "spdlog")
            project_settings()
    end
end

-- ---------------------------------------------------------------------------
-- Examples
-- ---------------------------------------------------------------------------
if has_config("standalone") then
    target("fold_trick")
        set_kind("binary")
        add_files("examples/fold_trick.cpp")
        project_settings()
        if is_plat("windows") then
            add_cxflags("/utf-8 /W4 /wd4702", {force = true})
        else
            add_cxflags("-Wall -Wextra", {force = true})
        end
end
