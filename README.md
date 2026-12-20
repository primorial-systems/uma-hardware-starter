# `uma-hardware-starter` — Open Benchtop Starter Kit for Primorial `UMA` Computational Surfaces

[![License: Apache-2.0](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](./LICENSE)
[![Lean 4 Verified](https://img.shields.io/badge/Lean_4_Proofs-primorial--lean-purple.svg)](https://github.com/primorial-systems/primorial-lean)

Build a real **25-node (`5×5`) physical elliptic computational surface** in a single evening using a home 3D printer, 40 standard `1.0 kΩ` resistors, and an `ESP32-WROOM-32` DevKit—and program it directly from Python using the [**`surfaceos`** (`primorial`)](https://github.com/primorial-systems/surfaceos) Write-Once SDK or our zero-install Chrome WebSerial Live Console.

## Included Starter Assets

- **`3d_print_stl/UMA_Day1_5x5_Weekend_Surface_P2S.stl`** — Watertight 3D-printable snap-lattice breadboard frame for a `5×5` (`25`-node, `40`-bond, `12`-perimeter-port) resistor admittance sheet.
- **`3d_print_stl/UMA_Faraday_C_Arch_Carrier_P2S.stl`** — Clip-on conductive shunt carrier for testing boundary impedance imaging.
- **`firmware_esp32/uma_day1_5x5_starter.ino`** — Arduino-ESP32 firmware applying `11` spatial dipole/Fourier boundary modes across `E01..E12`, sampling all `9` interior nodes on `12-bit` ADCs (Wi-Fi disabled for zero ADC2 jitter), and streaming `10 Hz` newline-delimited JSON over `115200`-baud USB-Serial.
- **`webserial_console/SurfaceOS_ESP32_Hardware_Console.html`** — Zero-install offline Chrome/Edge WebSerial live hardware visualizer.

## Drive From Python With [`surfaceos`](https://github.com/primorial-systems/surfaceos)

```python
import primorial as pri

# Identical Write-Once code runs on software ($0 BOM) OR attached ESP32 USB hardware!
ctx = pri.ExecutionContext(backend="hardware:usb")
dtn = pri.DtNSchurLayer2D(n_grid=5, p_ports=12, context=ctx)
print("Effective Resistance E01 <-> E07:", dtn.kron_effective_resistance(0, 6))
```

Machine-checked **Lean 4 + Mathlib4** proofs of Kirchhoff bond-disorder positive-semidefiniteness, exact Dirichlet-to-Neumann (`Λ_σ`) Schur elimination, Tellegen boundary-to-bulk energy balance, and open/closed-box First-Law passivity ($\mathrm{COP}_{\mathrm{total}} < 1$) are publicly available in [**`primorial-systems/primorial-lean`**](https://github.com/primorial-systems/primorial-lean).

## Commercial Multi-Regime Hardware (`UMA-169` Workstation)

For `200 × 200 mm` 4-layer `24`-port Kelvin `DtN`, `4.00 MHz` dual-varactor wave routing, `Super-Q` backplane loss recovery, `FaradaySight` sub-shield NDE collars, and `GeodesicCore` AI GPU cold-plate design, visit **[primorialsystems.com](https://primorialsystems.com)**.
