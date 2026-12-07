add_rules("mode.debug", "mode.release")
add_requires("libsdl3")
rule("glsl.preprocess")
set_extensions(".frag", ".vert")
on_build_file(function (target, sourcefile, opt)
	import("core.project.depend")
	local outputdir = path.join(target:targetdir(), "shaders")
	local outputfile = path.join(outputdir, path.filename(sourcefile))
	local dependfiles = {sourcefile}
	table.join2(dependfiles, os.files("shaders/include/**.glsl"))
	depend.on_changed(function ()
		os.mkdir(outputdir)
		print("Preprocessing: %s -> %s", sourcefile, outputfile)
		os.vrunv("glslang", {"-Ishaders/include", sourcefile})
		local outdata = os.iorunv("glslang", {"-E", "-Ishaders/include", sourcefile})
		local tmpfile = os.tmpfile()
		io.writefile(tmpfile, outdata)
		os.vrunv("mono", {"tools/shader_minifier.exe", "--format", "text", "--preserve-externals", tmpfile, "-o", outputfile})
		os.rm(tmpfile)
	end, {dependfile = target:dependfile(outputfile), files = dependfiles, changed = not os.isfile(outputfile)})
end)
rule_end()
target("digibrix")
set_kind("binary")
add_rules("glsl.preprocess")
set_languages("c++23")
add_files("src/**.c", "src/**.cpp", "src/**.cppm")
add_files("shaders/*.vert", "shaders/*.frag")
before_build(function (target)
	local outputdir = path.join(target:targetdir(), "shaders")
	local sources = os.files("shaders/*.vert")
	table.join2(sources, os.files("shaders/*.frag"))
	local expected = {}
	for _, file in pairs(sources) do
		expected[path.filename(file)] = true
	end
	for _, file in pairs(os.files(path.join(outputdir, "*"))) do
		if not expected[path.filename(file)] then
			os.rm(file)
		end
	end
	for _, dir in pairs(os.dirs(path.join(outputdir, "*"))) do
		os.rm(dir)
	end
end)
after_clean(function (target)
	os.rm(path.join(target:targetdir(), "shaders"))
end)
add_includedirs("include")
add_packages("libsdl3")
target_end()
