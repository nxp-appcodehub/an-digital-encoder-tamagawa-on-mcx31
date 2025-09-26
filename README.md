# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## How to implement Tamagawa protocol on MCXE31

This demo shows how to implement Tamagawa protocol (T-format and A-format) on MCXE31 using the FlexIO module to simulate digital encoder communication.

![](./image/freemaster.png)

### Background

**Tamagawa Protocol Overview**

Tamagawa is a widely used digital encoder communication protocol in industrial automation and motor control applications. It provides high-precision position feedback for servo motors and other motion control systems. The protocol supports both absolute and incremental position data transmission with built-in error detection and correction capabilities.

**Key Features of Tamagawa Protocol:**
- **High Precision**: Supports multi-turn and single-turn absolute position data
- **Error Detection**: Built-in CRC (Cyclic Redundancy Check) for data integrity
- **Temperature Monitoring**: Real-time temperature feedback from encoder
- **Status Information**: Comprehensive error and alarm reporting
- **Flexible Communication**: Supports multiple data formats (T-format and A-format)

**Protocol Formats:**

1. **T-Format (Tamagawa Format)**:
   - Synchronous serial communication
   - 8-bit data frames with start/stop bits
   - Control field (CF) for command specification
   - Status field (SF) for encoder status
   - Supports absolute position (ABS), multi-turn (ABM), encoder ID, and temperature data

2. **A-Format (Advanced Format)**:
   - Enhanced communication protocol
   - Supports CRC3 and CRC8 error detection
   - Multiple data readout modes (single-turn, multi-turn, combined)
   - EEPROM access for configuration
   - Temperature and status monitoring

**MCXE31B FlexIO Implementation**

This application demonstrates how to use the MCXE31B's FlexIO (Flexible I/O) module to implement Tamagawa protocol communication:

- **FlexIO Module**: Configurable peripheral that can emulate various communication protocols
- **Pin Configuration**: Uses three pins for TX (transmit), RX (receive), and DR (data ready)
- **Timer and Shifter Resources**: Utilizes FlexIO timers and shifters for precise timing control
- **Protocol Simulation**: Implements complete Tamagawa T-format communication stack

**Application Features:**
- Real-time encoder position reading (17-bit single-turn, 16-bit multi-turn)
- Encoder ID detection and verification
- Temperature monitoring with change detection
- Continuous position monitoring with configurable update rates
- Comprehensive error handling and status reporting
- Debug output via UART for monitoring and diagnostics

#### Boards: FRDM-MCXE31B
#### Categories: Motor Control
#### Peripherals: FlexIO
#### Toolchains: MCUXpresso IDE

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [FAQs](#step5) 
6. [Support](#step6)
7. [Release Notes](#step7)

## 1. Software<a name="step1"></a>

**Required Software Tools:**

- **MCUXpresso IDE**: Version 11.6.0 or later
  - Download from: https://nxp.com/mcuxpresso
  - Integrated development environment for NXP microcontrollers
  - Includes compiler, debugger, and project management tools

- **MCUXpresso SDK**: MCXE31B SDK package
  - Provides device drivers, middleware, and example projects
  - Includes FlexIO driver support for MCXE31B
  - Available through MCUXpresso SDK Builder

- **Terminal Emulator**: For viewing debug output
  - Recommended: Tera Term, PuTTY, or MCUXpresso IDE built-in terminal
  - Configuration: 115200 baud, 8-N-1

**Key Software Components:**
- FlexIO T-format driver (`fsl_flexio_t-format.c/h`)
- FlexIO A-format driver (`fsl_flexio_a-format.c/h`)
- Tamagawa protocol implementation (`t-format.c/h`, `a-format.c/h`)
- LPUART driver for debug console output
- Clock configuration and board support files

## 2. Hardware<a name="step2"></a>

**Required Hardware:**

- **FRDM-MCXE31B Development Board**
  - NXP Freedom development platform
  - Features MCXE31B microcontroller with ARM Cortex-M7 core
  - Built-in OpenSDA debug interface
  - Arduino-compatible headers for easy expansion
- **Tamagawa Encoder** (for testing with real hardware)
  - Any Tamagawa protocol compatible absolute encoder
  - Supports T-format or A-format communication
  - Power supply: Typically 5V or 12V (check encoder specifications)
- **RS485 boars**
  - see: https://wiki.dfrobot.com/Arduino_RS485_Shield_SKU__DFR0259
- **Connection Cables**
  - Jumper wires or custom cable for encoder connection
  - USB cable for board programming and debug communication

**Pin Connections (FlexIO):**

| Function | MCXE31B Pin | FlexIO Pin | Arduino Header |
|----------|-------------|------------|----------------|
| RX | PTA8 | FLEXIO_D6 | J1-2 |
| TX | PTA9 | FLEXIO_D7 | J2-4 |
| DR | PTA13 | FLEXIO_D8 | J2-8 |

**Power Requirements:**
- Board power: USB (5V)
- Encoder power: Separate supply as per encoder specifications
- Current consumption: Typical 50-100mA (board only)

**Portability Notes:**

- Code can be adapted to other MCXE series microcontrollers
- FlexIO pin assignments can be modified in source code
- Timer and shifter indices may need adjustment for different FlexIO configurations

## 3. Setup<a name="step3"></a>

### 3.1 Project Import and Build

1. **Import Project into MCUXpresso IDE:**
   
   ```
   File → Import → General → Existing Projects into Workspace
   Select the project root directory
   Click "Finish" to import
   ```
   
2. **Build the Project:**
   ```
   Right-click on project → Build Project
   Or use Ctrl+B to build
   Ensure no compilation errors
   ```

3. **Configure Debug Settings:**
   - Select the project in Project Explorer
   - Right-click → Debug As → MCUXpresso IDE LinkServer (inc. CMSIS-DAP) probes
   - The IDE will automatically detect the FRDM-MCXE31B board

### 3.2 Hardware Connections

1. **Connect FRDM-MCXE31B to PC:**
   - Use USB cable to connect the OpenSDA USB port
   - Board should be recognized as a debug interface

2. **Connect Tamagawa Encoder (Optional):**
   ```
   Encoder TX  → FRDM-MCXE31B PTA17 (D3)
   Encoder RX  → FRDM-MCXE31B PTA16 (D2)
   Encoder DR  → FRDM-MCXE31B PTA18 (D4)
   Encoder GND → FRDM-MCXE31B GND
   Encoder VCC → External Power Supply
   ```

3. **Terminal Setup:**
   - Open terminal emulator (115200, 8-N-1, no flow control)
   - Connect to the virtual COM port created by OpenSDA

### 3.3 Configuration Options

Key parameters can be modified in `main.c`:

```c
// Encoder resolution configuration
encoder.singleTurnRevolution = 17;  // 17-bit single turn (131,072 counts/rev)
encoder.multiTunrRevolution = 16;   // 16-bit multi turn (65,536 revolutions)

// FlexIO pin assignments
#define FLEXIO_T_FORMAT_TX_PIN    16  // PTA16
#define FLEXIO_T_FORMAT_RX_PIN    17  // PTA17
#define FLEXIO_T_FORMAT_DR_PIN    18  // PTA18
```
## 4. Results<a name="step4"></a>

### 4.1 Expected Terminal Output

When the application runs successfully, you should see output similar to:

```
kCLOCK_CoreSysClk:150000000Hz
kCLOCK_FlexioClk:150000000Hz
Encoder T-format example
FlexIO Root Clock is 150 MHz
[T-format] Encoder ID: 0x12
    Status: Success
[T-format] Multi-turn data: 1024, single-turn data: 65432
    Status: Success
[T-format] Temperature: 25
[0.10s] Encoder ID: 0x12
    Multi-turn data: 1024, single-turn data: 65500
    Temperature: 25
[0.20s] Encoder ID: 0x12
    Multi-turn data: 1024, single-turn data: 66000
    Temperature: 25
```

### 4.2 Application Behavior

**Initialization Phase:**
1. System clocks are configured and displayed
2. FlexIO module is initialized for T-format communication
3. Initial encoder ID is read and verified
4. First absolute position (ABS) and multi-turn (ABM) data is acquired
5. Initial temperature reading is performed

**Runtime Operation:**
1. **Continuous Monitoring**: Every 90ms, the application reads encoder position
2. **Change Detection**: Position or temperature changes are logged with timestamps
3. **Error Handling**: Communication errors are detected and reported
4. **Status Updates**: Real-time status information is displayed

### 4.3 Data Interpretation

**Position Data:**
- **Single-turn**: 0 to 131,071 counts (17-bit resolution)
- **Multi-turn**: 0 to 65,535 revolutions (16-bit resolution)
- **Resolution**: Depends on encoder specifications (typically 0.0027° per count)

**Status Information:**
- **Success**: Normal operation, data is valid
- **Frame Error**: Communication error detected
- **CRC Error**: Data integrity check failed

**Temperature Data:**
- Reported in degrees Celsius
- Updates when temperature changes by more than 1°C
- Range typically -40°C to +85°C

### 4.4 Troubleshooting

**No Encoder Connected:**
- Application will show frame errors but continue running
- Useful for testing FlexIO configuration and timing

**Communication Issues:**
- Check pin connections and signal integrity
- Verify encoder power supply and ground connections
- Ensure correct baud rate and timing configuration

**Performance Monitoring:**
- Monitor CPU usage and timing accuracy
- Verify FlexIO clock frequency matches requirements
- Check for timing violations in oscilloscope traces

## 5. FAQs<a name="step5"></a>

**Q: Can I use this code without a physical Tamagawa encoder?**
A: Yes, the application will run and demonstrate the FlexIO configuration and timing. You'll see frame errors in the output, but this is normal without an encoder connected.

**Q: What is the maximum communication speed supported?**
A: The FlexIO implementation supports standard Tamagawa baud rates up to 2.5 MHz. The actual speed depends on the encoder specifications and cable length.

**Q: Can I modify the pin assignments?**
A: Yes, you can change the FlexIO pin assignments by modifying the defines in `main.c`. Ensure the selected pins support FlexIO functionality on the MCXE31B.

## 6. Support<a name="step6"></a>

**Technical Support Resources:**

- **NXP Community Forum**: https://community.nxp.com/
  - Post questions about MCXE31B and FlexIO implementation
  - Search existing discussions on Tamagawa protocol

- **MCUXpresso IDE Support**: https://mcuxpresso.nxp.com/
  - IDE documentation and tutorials
  - SDK downloads and updates

- **MCXE31B Product Page**: https://www.nxp.com/products/processors-and-microcontrollers/arm-microcontrollers/general-purpose-mcus/mcx-arm-cortex-m/mcx-e-series-microcontrollers/mcxe31b-general-purpose-microcontroller-based-on-arm-cortex-m7-core:MCXE31B
  - Datasheet, reference manual, and application notes
  - Hardware design resources

- **FlexIO Documentation**: 
  - Reference manual chapter on FlexIO module
  - Application notes on FlexIO usage and configuration

- **Tamagawa Protocol Resources**:
  - Tamagawa Seiki official documentation
  - Industrial encoder communication standards

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXE31B-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-MOTOR%20CONTROL-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=motor_control)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-FLEXIO-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=flexio)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=mcux)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 7. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | September 2<sup>nd</sup> 2025 |

## Licensing

*If applicable - note software licensing here with links to licenses, otherwise remove this section*

## Origin

*if applicable - note components your application uses regarding to license terms - with authors / licenses / links to licenses, otherwise remove this section*