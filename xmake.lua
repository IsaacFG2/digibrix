set_xmakever("3.1.2")
rule("compiler.default")
on_load(function (target)
	import("core.project.config")
	import("lib.detect.find_tool")
	if config.get("toolchain") then
		return
	end
	if find_tool("clang") then
		target:set("toolchains", "clang")
	end
end)
rule_end()
add_rules("compiler.default")
set_policy("package.requires_lock", true)
set_policy("package.install_only", true)
add_rules("mode.debug", "mode.release")
add_requires("libsdl3 3.4.20")
target("digibrix")
set_kind("binary")
set_languages("c++23")
set_policy("build.c++.modules.clang.precompile_reduced_bmi", true)
set_policy("build.c++.modules.non_cascading_changes", true)
add_files("src/**.c", "src/**.cpp", "src/**.cppm")
if is_mode("release") then
	set_optimize("fastest")
	set_fpmodels("fast")
	if is_arch("x86*", "x64") then
		add_vectorexts("sse2")
	elseif is_arch("arm*", "aarch64") then
		add_vectorexts("neon")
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
add_packages("libsdl3")
target_end()
