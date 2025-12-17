# DSM_registration

Large-scale DSM (Digital Surface Model) registration using two-stage ICP (Iterative Closest Point).

![Picture1](https://github.com/Ggs1mida/DSM_registration/assets/32317924/66703956-d501-4873-b82c-c7c5ae0ba753)

## Description

This project provides tools for registering two Digital Surface Models (DSMs). It is designed to handle large-scale DSMs and supports both rigid (6DoF) and translation-only (3DoF) transformations.

The project includes two main executables:
- **`reg`**: Performs the registration between a source DSM and a reference DSM, outputting the aligned DSM and the transformation parameters.
- **`transform`**: Applies a known rigid transformation (rotation matrix and translation vector) to a DSM.

## Features

- **Two-stage ICP**: Efficiently handles large datasets.
- **Transformation Types**: Supports `rigid` (Rotation + Translation) and `translation` (Translation only).
- **Geospatial Support**: Uses GDAL to handle GeoTIFFs and spatial reference systems.
- **Cross-Platform**: Can be built on Windows and Linux (requires C++17).

## Dependencies

To build this project, you need the following dependencies installed:

*   **C++ Compiler**: Must support **C++17** (e.g., GCC 8+, Clang 7+, MSVC 2019+).
*   **CMake**: Version 3.10 or higher.
*   **Eigen3**: C++ template library for linear algebra.
*   **GDAL**: Geospatial Data Abstraction Library.
*   **nanoflann**: A C++11 header-only library for KD-Trees.

## Build Instructions

### Linux (Ubuntu/Debian)

1.  **Install Dependencies**:
    ```bash
    sudo apt-get update
    sudo apt-get install cmake build-essential libgdal-dev libeigen3-dev
    ```
    *Note: `nanoflann` is header-only. You may need to install it (e.g., `libnanoflann-dev` on some distros) or ensure it can be found by CMake.*

2.  **Clone and Build**:
    ```bash
    git clone https://github.com/Ggs1mida/DSM_registration.git
    cd DSM_registration
    mkdir build
    cd build
    cmake ..
    make
    ```

### Windows

1.  **Prerequisites**:
    -   Visual Studio 2019 or later.
    -   [vcpkg](https://github.com/microsoft/vcpkg) is recommended to manage dependencies (`eigen3`, `gdal`, `nanoflann`).

2.  **Build**:
    -   Open the project folder as a CMake project in Visual Studio.
    -   Or use the command line:
        ```cmd
        mkdir build
        cd build
        cmake .. -DCMAKE_TOOLCHAIN_FILE=[path_to_vcpkg]/scripts/buildsystems/vcpkg.cmake
        cmake --build . --config Release
        ```

## Usage

### 1. Registration (`reg`)

Calculates the transformation to align the **source** DSM to the **reference** DSM.

```bash
./reg -src <source_path> -dst <ref_path> [options]
```

#### Arguments
*   `-src`: **(Required)** Path to the source (moving) DSM file (GeoTIFF).
*   `-dst`: **(Required)** Path to the reference (fixed) DSM file (GeoTIFF).
*   `-type`: Transformation type. Options: `rigid` (default), `translation`.
*   `-icp_num_pts`: Ratio of points used for ICP sampling (default: `0.001`).
*   `-icp_max_iter`: Maximum number of ICP iterations (default: `100`).
*   `-icp_rmse_threshold`: RMSE threshold for early stopping (default: `1e-5`).

#### Example
```bash
./reg -src ./data/source.tif -dst ./data/reference.tif -type rigid
```
This will generate a registered file (e.g., `source_reg.tif`) in the same directory as the source file.

---

### 2. Transformation (`transform`)

Applies a specific rotation and translation to a DSM. This is useful if you already know the transformation parameters or want to apply the same transformation to multiple files.

```bash
./transform -i <input_path> -rotation <r11> ... <r33> -translation <t1> <t2> <t3> [options]
```

#### Arguments
*   `-i`: **(Required)** Input DSM file path.
*   `-rotation`: **(Required)** Rotation matrix (9 elements: `r11 r12 r13 r21 r22 r23 r31 r32 r33`).
*   `-translation`: **(Required)** Translation vector (3 elements: `t1 t2 t3`).
*   `-reso`: Resolution of the DSM (default: `0.5`).
*   `-rot_center_x`: X coordinate of the rotation center (default: `0.0`).
*   `-rot_center_y`: Y coordinate of the rotation center (default: `0.0`).

#### Example
```bash
./transform -i ./data/source.tif \
  -rotation 0.99 0.01 0.0 -0.01 0.99 0.0 0.0 0.0 1.0 \
  -translation 10.5 -5.2 0.0
```
This will generate a transformed file (e.g., `source_transformed.tif`).

## Project Structure

*   **`reg/`**: Contains `main_reg.cpp`, the entry point for the registration tool.
*   **`transform/`**: Contains `main_transform.cpp`, the entry point for the transformation tool.
*   **`src/`**: Shared core libraries and utilities:
    *   `ICP.cpp/h`: Iterative Closest Point algorithm implementation.
    *   `kdtree.cpp/h`: KD-Tree wrapper/implementation.
    *   `svd.cpp/h`: Singular Value Decomposition utils.
    *   `argparse.hpp`: Command-line argument parsing.
