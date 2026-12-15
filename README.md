# Dict

C++ can express generic "dictionary" objects using cppreflect.

-- https://github.com/getml/reflect-cpp

This project defines a utility class called "Dict" which contains useful
functions for dealing with dictionaries in C++ along with some typedefs
for reflect-cpp to make the types shorter and clearer.

A simple Monad is provided which will allow simple syntax that won't throw which
may be useful.

To use the Monad, just pass in any DictG based object (even an optional) and then drill
into your dictionary like so:

```
  Dict(test).object("hello").vector(3).string();
```

If it is good, the string will be valid other wise you will get an appropriate error.

## Key Features

### 1. Safe Dictionary Navigation
The Dict library provides safe navigation through dictionaries with error handling built-in. Instead of throwing exceptions when keys don't exist or values have wrong types, it returns `std::optional` values or error strings.

### 2. Monad-style Access
The library provides a monad that allows safe navigation through nested dictionaries:
```cpp
Dict(test).object("hello").vector(3).string();
```

### 3. Path-based Navigation
Support for dot-separated paths to access deeply nested elements:
```cpp
Dict(complexObj).object("views").object("timeline").object("endDate").string();
```

### 4. Type-safe Extraction
Functions to safely extract different data types:
- `getString()` - Extract strings
- `getNum()` - Extract integers  
- `getDouble()` - Extract floating-point numbers
- `getBool()` - Extract booleans
- `getObject()` - Extract nested objects
- `getVector()` - Extract arrays/vectors

### 5. JSON/YAML Support
Can parse JSON and YAML files into dictionary structures, supporting:
- Standard JSON/YAML parsing
- External file inclusion (special syntax for including other JSON files)
- Pretty printing and formatting

### 6. Utility Functions
- `removeKey()` - Remove specific keys from dictionaries
- `filterKeys()` - Filter dictionaries to keep only specified keys
- `getFirstKey()` - Get the first key from a dictionary
- `flatten/unflatten()` - Convert nested structures to/from flat representations
- `find_pointer/set_at_pointer()` - Path-based find/set operations (similar to boost::json)

### 7. Error Handling
Rather than throwing exceptions, the library uses a safe approach:
- Returns `std::optional` values for successful operations
- Returns appropriate error messages for invalid operations
- The monad provides helpful error strings with path information

## Including external files

The format allows for including external JSON files in a JSON file with this format:

```
[
  {
    "obj": {
      "...": "<filename.json>",
      "xxx": "something"
    }
  }
]
```

In this case, the contents of "obj" will be an object that is the contents of "filename.json".
You can set extra properties, but they must be defined AFTER the "...".

## Prerequisites

#### Linux

```
sudo apt-get install -y git g++ gcc build-essential git make pkg-config cmake
```

#### Mac

```
brew install bison pkg-config
```

### CMake

We need CMake 3.30.

#### Linux

```
sudo apt remove -y --purge --auto-remove cmake
```

#### From source (Mac and linux)
```
wget https://cmake.org/files/v3.30/cmake-3.30.5.tar.gz
tar -xzvf cmake-3.30.5.tar.gz
cd cmake-3.30.5
./bootstrap
make -j$(nproc)
sudo make install
```

### Boost

#### from source (Mac and linux)

```
wget https://github.com/boostorg/boost/releases/download/boost-1.85.0/boost-1.85.0-b2-nodocs.tar.gz
tar xzf boost-1.85.0-b2-nodocs.tar.gz 
cd boost-1.85.0
./bootstrap.sh --prefix=/usr/local
sudo ./b2 install boost.stacktrace.from_exception=off
```

### cpp-reflect

#### from source (Mac and linux)

```
git clone https://github.com/getml/reflect-cpp.git
cd reflect-cpp
git submodule update --init
./vcpkg/bootstrap-vcpkg.sh # Linux, macOS
./vcpkg/bootstrap-vcpkg.bat # Windows
cmake -S . -B build -DCMAKE_CXX_STANDARD=20 -DCMAKE_BUILD_TYPE=Release -DREFLECTCPP_BSON=ON
cd build
make -j4  CFLAGS="-DREFLECT_CPP_C_ARRAYS_OR_INHERITANCE" # Mac, Linux
make -j4  CFLAGS="-DREFLECT_CPP_C_ARRAYS_OR_INHERITANCE" --config Release # MSVC
sudo make install
```

You'll also need the C driver to get the BSON stuff.

```
git clone https://github.com/mongodb/mongo-c-driver.git
cd mongo-c-driver
cmake .
make -j4
sudo make install
```

## Building and testing

Build this project:

```
git clone https://github.com/visualopsholdings/dict.git
cd dict
cmake -S . -B build
cmake --build build -j4
ctest --test-dir build
```

## Interactive debugging on a Mac

There is a cool little script you can use like this in a command window:

```
cd build
../run.sh ../test ./PtrTest simple
```

This will monitor the "test" directory for changes to a file, if it finds them it will do a "make" and then if that is successful it will run the program "./TestSpatial" specifying the test "scaleAndCenter" to run.

You can split your screen to see this command window and your text editor and interactively make changes, save and see results :-)

If you want to compile things that change in the source dir, just change the command to

```
../run.sh ../src ./PtrTest simple
```

You will need:

```
brew install fswatch
```

## Windows

You need VCPKG.

```
git clone https://github.com/microsoft/vcpkg C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat
```

You will also need to do this in Powershell:

```
[System.Environment]::SetEnvironmentVariable("VCPKG_ROOT", "C:\vcpkg", "User")
```

ALSO, you need to use "1.51" of the Visual Studio build tools. This is baked into the CMakePresets.json file but it
allows the reflectcpp code to compile properly.

To get the prerequsits, first

```
C:\vcpkg\vcpkg.exe install
```

```
C:\vcpkg.exe install
```

## License

Dict is licensed under [version 3 of the GNU General Public License] contained in LICENSE.

## Change Log

### 7-Nov-2025

- Broke "dict" out from flo::Generic and made it it's own project.

### 8-Nov-2025

- add "makeDictO" to allow dictionary initialisation.

### 13-Nov-2025 to 15-Nov-2025

- Implement find_pointer and set_at_pointer.

### 17-Nov-2025 to 18-Nov-2025

- Implement a simple monad to make testing a lot easier and more expressive.

### 8-Dec-2025

- Boolean and Num support in monad.

### 9-Dec-2025

- removeKey()

### 6-Mar-2026

- filterKeys()

### 29-Mar-2026

- Implement simple "expect()"

### 15-Apr-2026

- Implement "getFirstKey".

### 27-Jun-2026

- Implement includes.

### 23-Sep-2026

- Implement doubles.

### 27-Nov-2026

- remove YAML due to cross platform library issues.

### 2-Dec-2026
### 4-Dec-2026

- Windows build support.

### 11-Dec-2026

- Add in empty.

### 14-Dec-2026

- Add in "flatten" and "unflatten".
- "unFlatten" was primarily written By Claude and Opus 5.5.

### 15-Dec-2026

- New tests and implementation implented (largly) by Qwen3 hosted in ollama on Mac OS X
