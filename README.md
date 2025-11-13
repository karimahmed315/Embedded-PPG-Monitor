![Banner](docs/banner.svg)

# Embedded-PPG-Monitor — University Project • October 2023

A real-time photoplethysmography (PPG) heart-rate monitor implemented on an STM32 MCU. This system integrates a precision analog front-end with a custom FFT-based digital signal processing pipeline to estimate heart rate (BPM) and blood oxygen saturation (SpO2).

## System Overview
The system processes reflected light signals through an analog conditioning chain before digitizing and analyzing the frequency spectrum on the microcontroller.

```mermaid
graph LR
	A[Photodiode] --> B[TIA]
	B --> C[Filter HPF/LPF]
	C --> D[Gain]
	D --> E[STM32 ADC]
	E --> F[DSP Pipeline]
	F --> G[Windowing]
	G --> H[FFT]
	H --> I[Peak Detect]
	I --> J[BPM Output]
```

## Key Features
- Heart Rate Estimation: Real-time BPM detection using spectral analysis (FFT) to isolate physiological signals from noise (0.67–3.0 Hz band).
- SpO2 Calculation: Dual-wavelength (RED/IR) time-division multiplexing to calculate oxygen saturation via ratio-of-ratios.
- Multi-modal Output: Results are output via local LCD, RS485 telemetry, and a CPLD-driven 7-segment display.

## Repository Structure
This repository contains the firmware, Verilog logic, and simulation tools developed for the project.

| Component | Path | Description |
|---|---|---|
| DSP Core | `dsp/` | FFT abstraction, Hann windowing, and spectral peak tracking. |
| Sensors | `sensors/` | LED modulation, DMA-based ADC acquisition, and SpO2 math. |
| Comms | `comm/` | RS485 driver with CRC8 framing. |
| Display | `display/` | LCD1602 (HD44780) driver. |
| FPGA/CPLD | `cpld/` | Verilog modules (clock divider, FSM, LED decoder). |
| Tools | `tools/` | Python scripts for synthetic PPG waveform generation. |

## Technical Implementation

### Analog Signal Chain
The front-end utilizes a Transimpedance Amplifier (TIA) to convert photocurrent to voltage, followed by active high-pass and low-pass filters to remove DC baseline drift and anti-alias the signal before ADC sampling.

### Digital Signal Processing
- Sampling: STM32 ADC operates in circular buffer mode via DMA, synchronized with a hardware timer.
- Spectral Analysis: A Hann window is applied to reduce spectral leakage before computing the FFT.
- Algorithm: The system identifies the dominant frequency peak within the physiological heart rate band to determine BPM, using smoothing filters to mitigate jitter.

### Hardware Logic (CPLD)
A dedicated Verilog pipeline in `cpld/` offloads display logic, implementing a finite state machine (FSM) and shift registers to drive a 7-segment display interface.

## Host Simulation (Windows)
Use the provided host build target to simulate the DSP pipeline using synthetic data.

```cmd
rem Build for host
make BUILD=host

rem Run simulation
embedded_ppg_monitor_host.exe
```

## License
This project is open source. See `LICENSE` for details.
