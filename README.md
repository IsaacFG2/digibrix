# Digibrix

Digibrix is a work-in-progress, self-hostable, cross-platform game engine heavily inspired by Roblox, aiming to provide an open-source alternative to its proprietary engine.

## Table of Contents
- [Prerequisites](#prerequisites)
- [Building the Project](#building-the-project)
- [Contributing](#contributing)
- [License](#license)
- [Third-Party Libraries](#third-party-libraries)

## Prerequisites
- [Xmake v3.1.3](https://xmake.io/)
- A C++23 compatible compiler like **Clang** (preferred), GCC or MSVC.

## Building the Project
```bash
# Clone the repository.
git clone --depth 1 https://github.com/IsaacFG2/digibrix.git

# Navigate to the project directory.
cd digibrix

# Make sure Xmake is installed.
# Only run if you don't already have Xmake.
curl -fsSL https://xmake.io/shget.text | bash

# Build the project.
xmake

# Run the project.
xmake run
```

## Contributing
Contributions are welcome! Please open an issue first to discuss what you would like to change, or submit a pull request.

## License
Distributed under the [GPL-3.0 license](LICENSE).

## Third-Party Libraries
- [SDL3](https://github.com/libsdl-org/SDL)
- [GLAD 2](https://github.com/dav1dde/glad)
- [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader)
- [stb](https://github.com/nothings/stb)
