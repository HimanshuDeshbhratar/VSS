# Kuksa C++ Client Project

## Project Overview

This project folder contains a C++ based client library for communicating with the Kuksa DataBroker using the Kuksa Proto v2 API. The client provides a high-level interface for interacting with vehicle signals such as HVAC, battery status, and tire pressure through the Kuksa data broker infrastructure.

## Project Structure

```
C:\Project\
├── src/                          # Core implementation files
├── include/                      # Public header files
├── example/                      # Example applications
├── proto/                        # Protocol Buffer definitions
├── generated/                    # Generated protobuf files
├── build/                        # Build output directory
├── cmake/                        # CMake configuration files
├── conan/                        # Conan package profiles
├── kuksa-databroker/            # Kuksa DataBroker submodule
├── kuksa-incubation/            # Additional Kuksa components
├── CMakeLists.txt               # Main CMake configuration
├── conanfile.py                 # Conan dependency configuration
├── justfile                     # Just build automation (optional)
└── README.md                    # This file
```

## Detailed File Descriptions

### Core Implementation Files (`src/`)

#### `KuksaVehicleAdapter.cpp`
- **Purpose**: Main adapter class that handles communication with the Kuksa DataBroker
- **Functionality**:
  - Establishes gRPC connection to the broker
  - Implements getValue, publishValue, and subscribe methods
  - Handles protobuf message serialization/deserialization
  - Manages subscription threads and callbacks
  - Provides metadata retrieval for signals

#### `HVACManager.cpp`
- **Purpose**: Specialized manager for HVAC (Heating, Ventilation, Air Conditioning) systems
- **Functionality**:
  - Provides high-level API for HVAC signal management
  - Handles temperature, fan speed, air distribution controls
  - Supports multi-row cabin configurations (Row1-Row4)
  - Type-safe signal operations with enum-based interface

#### `BatteryManager.cpp`
- **Purpose**: Manager for electric vehicle battery systems
- **Functionality**:
  - Monitors battery state of charge, voltage, temperature
  - Handles charging-related signals (current, voltage, plug status)
  - Provides battery health and performance metrics
  - Manages energy consumption and charging statistics

#### `TirePressure.cpp`
- **Purpose**: Manager for tire pressure monitoring systems
- **Functionality**:
  - Monitors tire pressure and temperature
  - Provides low pressure warnings
  - Handles left/right tire configurations
  - Real-time tire condition monitoring

#### `kuksa_client.cpp`
- **Purpose**: Legacy client implementation (if present)
- **Functionality**: Provides backward compatibility or alternative implementation

### Header Files (`include/`)

#### `KuksaVehicleAdapter.h`
- **Purpose**: Public interface for the main adapter class
- **Defines**:
  - Connection methods (`connect_v2`)
  - Data retrieval methods (`getValue`, `getValues`)
  - Publishing methods (`publishValue`)
  - Subscription callbacks (`kuksaCallbackV2`)

#### `kuksaclient.h`
- **Purpose**: Alternative/legacy client interface
- **Defines**: Similar functionality to KuksaVehicleAdapter with different implementation

#### Signal-Specific Headers:

##### `HVACSignals.h`
- **Purpose**: Defines HVAC signal enumerations and VSS path mappings
- **Contains**:
  - `HVACSignal` enum with all HVAC-related signals
  - `toVSSPath()` function mapping enums to VSS (Vehicle Signal Specification) paths
  - Support for ambient temperature, air conditioning, defroster controls
  - Multi-row cabin configuration support

##### `BatterySignals.h`
- **Purpose**: Defines battery signal enumerations and VSS path mappings
- **Contains**:
  - `BatterySignal` enum covering voltage, current, charging, temperature
  - VSS path mappings for all battery-related signals
  - Charging system signals (AC/DC, multi-phase)
  - Battery health and state monitoring signals

##### `TirePressureSignals.h`
- **Purpose**: Defines tire pressure signal enumerations and VSS path mappings
- **Contains**:
  - `TireSignal` enum for pressure, temperature, and status
  - VSS path mappings for wheel-specific signals
  - Left/right tire differentiation

#### Manager Headers:

##### `HVACManager.h`, `BatteryManager.h`, `TirePressureManager.h`
- **Purpose**: Public interfaces for domain-specific managers
- **Provide**:
  - Type-safe getter/setter methods
  - Generic signal access methods
  - Enum-based signal operations
  - Unit information retrieval
  - Subscription and publishing capabilities

### Example Applications (`example/`)

#### `client1.cpp`
- **Purpose**: Comprehensive example demonstrating all manager functionalities
- **Features**:
  - Interactive command-line interface
  - Supports get/set/subscribe/publish operations
  - Demonstrates HVAC, Battery, and Tire Pressure management
  - Shows proper connection handling and error management
  - Command parsing for user interaction

#### `client2.cpp`
- **Purpose**: Alternative example or specific use case demonstration

#### `example.cpp`, `main.cpp`
- **Purpose**: Additional example implementations showing different usage patterns

### Protocol Buffer Definitions (`proto/`)

#### `kuksa/val/v1/` and `kuksa/val/v2/`
- **Purpose**: Kuksa VAL (Vehicle Abstraction Layer) API definitions
- **Files**:
  - `val.proto`: Core VAL service definitions (GetValue, Subscribe, Publish, etc.)
  - `types.proto`: Data type definitions (Value, Datapoint, Metadata)

### Build Configuration Files

#### `CMakeLists.txt` (Root)
- **Purpose**: Main CMake build configuration
- **Configures**:
  - C++ standard (C++14)
  - Package dependencies (gRPC, Protobuf, spdlog)
  - Subdirectory inclusion
  - Build flags and options

#### `src/CMakeLists.txt`
- **Purpose**: Source directory build configuration
- **Defines**:
  - Library target creation
  - Source file compilation
  - Dependency linking
  - Installation rules

#### `example/CMakeLists.txt`
- **Purpose**: Example applications build configuration
- **Creates**: Executable targets for each example application

#### `src/generate.cmake`
- **Purpose**: Protocol buffer code generation
- **Functionality**:
  - Automatically finds all .proto files
  - Generates C++ protobuf code
  - Generates gRPC service stubs
  - Sets up include directories for generated code

#### `cmake/config.cmake`
- **Purpose**: Package configuration for library installation
- **Creates**: CMake configuration files for downstream projects

#### `conanfile.py`
- **Purpose**: Conan package manager configuration
- **Defines**:
  - Project metadata (name, version)
  - Build requirements (gRPC 1.50.0, spdlog 1.15.0)
  - Build settings and generators

### Generated Files (`generated/` and `build/`)

#### Generated Protocol Buffer Files
- **Purpose**: Auto-generated C++ code from .proto files
- **Types**:
  - `.pb.h/.pb.cc`: Protobuf message definitions
  - `.grpc.pb.h/.grpc.pb.cc`: gRPC service stubs
- **Location**: Both `generated/` and `build/src/proto/`

#### Build Artifacts (`build/`)
- **bin/**: Compiled executable files (examples)
- **lib/**: Compiled library files (`libkuksaclient.so`)
- **CMakeFiles/**: CMake build system files
- **Makefile**: Generated build rules

## Key Components and Their Functions

### 1. KuksaVehicleAdapter
- **Role**: Central communication hub with the Kuksa DataBroker
- **Key Methods**:
  - `connect_v2()`: Establishes gRPC connection
  - `getValue()`: Retrieves single signal value
  - `publishValue()`: Publishes signal value to broker
  - `subscribe()`: Sets up real-time signal subscriptions

### 2. Domain Managers (HVAC, Battery, TirePressure)
- **Role**: High-level interfaces for specific vehicle domains
- **Features**:
  - Type-safe signal access using enums
  - Automatic VSS path resolution
  - Domain-specific data validation
  - Simplified API for common operations

### 3. Signal Definition System
- **Role**: Maps application-level signal names to VSS paths
- **Benefits**:
  - Compile-time signal validation
  - Automatic path generation
  - Centralized signal definitions
  - Easy maintenance and updates

## Building the Project

### Prerequisites

1. **C++ Compiler**: GCC 7+ or Clang 5+ with C++14 support
2. **CMake**: Version 3.15 or higher
3. **Conan**: Package manager for C++ dependencies
4. **Protocol Buffers**: Compiler and runtime
5. **gRPC**: Communication framework
6. **spdlog**: Logging library
7. **WSL**: Required linux environment for the project

### Manual Build Steps

1. **Install Conan dependencies**:
   ```powershell
   conan install . --build=missing -pr:b conan/profile_x86_64_Release.txt -pr:h conan/profile_x86_64_Release.txt
   ```

2. **Generate build files**:
   ```powershell
   cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake
   ```

3. **Build the project**:
   ```powershell
   cmake --build build --config Release
   ```

4. **Install (optional)**:
   ```powershell
   cmake --install build --prefix install_dir
   ```

### Alternative Build (using Make on Unix systems)
If building on WSL or Linux:
```bash
cd build
make -j$(nproc)
```

## Running Examples

### Start Kuksa DataBroker
First, ensure the Kuksa DataBroker is running:
```powershell
docker run --rm -it -p 55555:55555 ghcr.io/eclipse-kuksa/kuksa-databroker:main --insecure
```

# CLI Command
This is the new CLI command which is based on the new python SDK version. This is not publicly authenticated. To get the access of this CLI version, we need to generate a key or token for specific duration like week or month.

Run this below command on another terminal for testing-

    docker run -it --rm \
      --network=host \
      ghcr.io/eclipse-kuksa/kuksa-python-sdk/kuksa-client:latest \
      grpc://127.0.0.1:55555

Following are the commands which supports the new kuksa CLI version-
    getMetaData      getValues        setValues          updateMetaData
    getTargetValue   setTargetValue   subscribe        
    getTargetValues  setTargetValues  subscribeMultiple
    getValue         setValue         unsubscribe      


Example for CLI testing-
getValue Vehicle.Speed
setValue 
### Run Examples
```powershell
cd build/bin
./client1.exe
```

The example provides an interactive interface:
```
> get Battery CurrentVoltage
> set HVAC AmbientAirTemperature 22.5
> subscribe HVAC Row1_Driver_Temperature
> exit
```

## Generating Protocol Buffers

If you modify .proto files, regenerate the code:
```powershell
protoc --proto_path=proto --cpp_out=generated --grpc_out=generated --plugin=protoc-gen-grpc=grpc_cpp_plugin.exe proto/kuksa/val/v2/*.proto
```

## Cross-Machine Communication

### Client and DataBroker on Different Machines

1. **Network Configuration**:
   - Ensure port 55555 is accessible between machines
   - Configure firewall rules to allow gRPC traffic
   - Verify network connectivity

2. **Update Connection String**:
   ```cpp
   // In your client code
   adapter->connect_v2("BROKER_IP_ADDRESS:55555");
   ```

3. **Security Considerations**:
   - Use TLS for production deployments
   - Implement proper authentication
   - Consider VPN for secure communication

### DataBroker Configuration for Remote Access
```bash
# Run DataBroker with external binding
docker run --rm -it -p 0.0.0.0:55555:55555 ghcr.io/eclipse-kuksa/kuksa-databroker:main --insecure --address 0.0.0.0
```

## Development Workflow

1. **Add New Signal**: Update appropriate `*Signals.h` file
2. **Implement Manager Method**: Add to corresponding manager class
3. **Update Example**: Demonstrate usage in example applications
4. **Test**: Verify with real DataBroker instance
5. **Document**: Update this README with new functionality

## Troubleshooting

### Common Build Issues
- **Missing Dependencies**: Run `conan install` with `--build=missing`
- **CMake Errors**: Check CMake version and toolchain file
- **Protobuf Generation**: Ensure protoc is in PATH

### Runtime Issues
- **Connection Failed**: Verify DataBroker is running and accessible
- **Signal Not Found**: Check VSS path mapping in signal headers
- **Permission Denied**: Ensure proper authentication tokens

## API Status

| Kuksa v2 API       Implementation Status |
|--------------------|---------------------|
| GetValue           |  Complete           |
| GetValues          |  Complete           |
| Subscribe          |  Complete           |
| PublishValue       |  Complete           |
| ListMetadata       |  Partial            |
| Actuate            |  Not Implemented    |


## Contributing

1. Follow existing code style and patterns
2. Add appropriate unit tests
3. Update documentation
4. Ensure cross-platform compatibility
5. Test with actual Kuksa DataBroker

## License

This project is licensed under the Apache License 2.0. See LICENSE file for details.

# CPP based Kuksa client

A pluggable C++ based library to talk to [kuksa-databroker](https://github.com/eclipse-kuksa/kuksa-databroker)
based on kuksa-proto v2 API

Supported APIs from proto files

| Kuksa v2 API       | C++ client status  |
| ------------------ | -------------------|
| GetValue           | :white_check_mark: |
| GetValues          | :white_check_mark: |
| Subscribe          | :white_check_mark: |
| SubscribeById      | :x:|
| Actuate            | :white_check_mark: |
| BatchActuate       | :x:|
| ListMetadata       | :x:|
| PublishValue       | :white_check_mark: |
| OpenProviderStream | :x:|
| GetServerInfo      | :white_check_mark: |

> [!NOTE]
> Refer [example_v2](./example/example_v2.cpp) for API usage


## Proto

Proto sources are available in the submodule kuksa-common

## Examples

- based on kuksa::v2 API client1.cpp

### Running examples

```shell
./bin/client1
```



