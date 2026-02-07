# Virtual HDD w/ C++ and Testing w/ Python

This project simulates a virtual hard drive using C++ for the core functionality and Python for testing. This was a fun experiment to practice C++ development, particularly with simulated I/O, threading, and mutex synchronization. It's also pretty relevant to my work at Western Digital, where I tend to think about how to deal with storage systems and performance optimization.

## Using CMake

[CMake](https://cmake.org/download) is pretty cool, although I haven't tested it on MacOS or Linux yet, hence all the Windows checks. I can see why it's popular for cross-platform development.

Create a build directory:

```bash
mkdir build
cd build
```

Run CMake to configure the project:

```bash
cmake ..
```

Build the project:

```bash
cmake --build .
```

You can also build in Release mode, which makes the binary smaller:

```bash
cmake --build . --config Release
```

## Testing

I wouldn't take them too seriously, since the point of the project was to practice C++ and linking to Python, but they do cover some basic functionality of the virtual drive.

To run the tests, make sure you have the built library available and then execute the test script:

```bash
python tests/test_driver.py
```
