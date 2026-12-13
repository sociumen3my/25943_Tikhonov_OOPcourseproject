# Delivery Order Management System

- **Course** Object-Oriented Programming
- **Author** Dmitry Olegovich Tikhonov, group 25943
- **Supervisor** Vladimir Vladimirovich Guzanov

Create orders, assign them to couriers and track each delivery. The Qt app and the console app both save data in `data.txt`.

## Build and run

Use CMake 3.16 or later and a C++17 compiler. Install Qt 6 Widgets for the window. If GoogleTest is missing, CMake downloads it from GitHub.

```sh
cmake -S delivery-system -B build
cmake --build build
./build/delivery_gui
```

For the console, run `./build/delivery`. To run the tests, use `cd build` and then `ctest --output-on-failure`.

Open [docs/html/index.html](docs/html/index.html) in a browser to read the Doxygen guide. To rebuild it, install Doxygen and Graphviz and run `doxygen Doxyfile` in the project folder.
