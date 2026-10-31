# macOS / Homebrew build

The recommended first build is against OCCT 7.9.x and Eigen 3.4.x.

```bash
brew install cmake ninja opencascade eigen@3 fmt spdlog
```

Because `eigen@3` is keg-only, give CMake explicit package prefixes:

```bash
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCADPP_BUILD_EXAMPLES=ON \
  -DCADPP_BUILD_TESTS=ON \
  -DCMAKE_PREFIX_PATH="$(brew --prefix eigen@3);$(brew --prefix opencascade);$(brew --prefix fmt);$(brew --prefix spdlog)"

cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

For the first verification pass, keep the Debug build and tests enabled. Once all tests pass, repeat with `-DCMAKE_BUILD_TYPE=Release`.

## If CMake cannot find OpenCASCADE

Locate its config file:

```bash
find "$(brew --prefix opencascade)" -name 'OpenCASCADEConfig.cmake' -o -name 'opencascade-config.cmake'
```

Then add the containing package prefix to `CMAKE_PREFIX_PATH` or set the package directory explicitly, for example:

```bash
cmake -S . -B build \
  -DOpenCASCADE_DIR=/path/to/the/cmake/package/directory \
  -DCMAKE_PREFIX_PATH="$(brew --prefix eigen@3);$(brew --prefix fmt);$(brew --prefix spdlog)"
```

## If OCCT reports a missing versioned TBB dylib

Homebrew upgrades can occasionally leave an installed OCCT package referring to an older TBB bottle. Reinstall both packages and configure again:

```bash
brew reinstall tbb opencascade
rm -rf build
```

The project CMake also detects common missing Homebrew TBB dylib references and disables examples with a warning rather than failing mysteriously at their link step.
