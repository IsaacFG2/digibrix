add_rules("mode.debug", "mode.release")
add_requires("pkgconfig::sdl3")
target("digibrix")
set_kind("binary")
set_languages("c++23")
add_files("src/**.c", "src/**.cpp", "src/**.cppm")
if is_mode("release") then
	set_optimize("fastest")
	set_fpmodels("fast")
	if is_arch("x86_64") then
		add_vectorexts("avx") --Baseline for modern CPUs.
	elseif is_arch("arm64", "aarch64") then
		add_vectorexts("neon") --Technically mandatory for 64-bit ARM64 CPUs, but i will keep it, just in case.
	end
end
before_build(function (target)
	os.rm(path.join(target:targetdir(), "shaders"))
	os.rm(path.join(target:targetdir(), "assets"))
end)
after_build(function (target)
	os.cp(path.join(os.projectdir(), "shaders"), target:targetdir())
	os.cp(path.join(os.projectdir(), "assets"), target:targetdir())
end)
after_clean(function (target)
	os.rm(path.join(target:targetdir(), "shaders"))
	os.rm(path.join(target:targetdir(), "assets"))
end)
add_includedirs("include")
add_packages("pkgconfig::sdl3")
target_end()
