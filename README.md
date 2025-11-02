# LMX2581 uWire bit-bang (Zephyr)

Bit-bang TI uWire to program an LMX2581 with GPIOs defined in a devicetree overlay. Frames are 32 bits (MSB-first). You hardcode your register values in `main.c` as full 32-bit frames where the 4 LSBs carry the register address.

Pin mapping (Port 1):
- P1.00 -> DATA
- P1.01 -> CE
- P1.02 -> LE
- P1.03 -> CLK
 - P2.05 -> BUSY (high while programming)

These pins are bound via `app.overlay`, not hardcoded in C.

## Files
- `app.overlay` — Devicetree bindings for the four GPIOs, using `&gpio1` pins 0–3
  - Also defines `busy-gpios = <&gpio2 5 GPIO_ACTIVE_HIGH>` to drive a programming indicator
- `src/lmx2581.h/.c` — Self-contained uWire bit-bang driver
  - `lmx2581_init()` configures pins and sets idle levels (CE high)
  - `lmx2581_write32(word)` sends a 32-bit word MSB-first and LE-latches it
  - `lmx2581_program_begin()` / `lmx2581_program_end()` assert/deassert BUSY if defined
- `src/main.c` — Minimal app; import the driver and call `lmx2581_*` as needed

## Assumptions
- Zephyr RTOS; your board exposes `gpio1` (common on many Nordic-based boards). The overlay references `&gpio1`.
- TI uWire timing: CLK rising edge shifts data; LE rising edge latches the register; CE high enables the device.

## How to use
1. Open `src/main.c` and add your writes as full frames. You can optionally bracket a sequence with BUSY:
  - `lmx2581_program_begin();`
  - `lmx2581_write32(((0x1234567u & 0x0FFFFFFFu) << 4) | (LMX2581_R5 & 0xFu)); // data=0x1234567 to R5`
  - `lmx2581_program_end();`
  The 4 LSBs of the 32-bit frame are the register address A[3:0], and the upper 28 bits are DATA[27:0].
2. If your board doesn’t provide `gpio1` or the pins differ, edit `app.overlay` accordingly.
3. Increase `UWIRE_DELAY_US` in `src/lmx2581.c` if you need slower edges.

## Build and flash
Select your BL54L15 board during build (replace `<BOARD>` with the board name you use in Zephyr):

```powershell
# From the project root
west build -b <BOARD> -s . -t run
# or
west build -b <BOARD> -s .
west flash
```

## Notes and tips
- Idle levels: CLK=0, LE=0, DATA=0, CE=1.
- If the LMX doesn’t respond, try pulsing CE low-high before the first write.
- Verify with a logic analyzer: DATA valid before CLK rising edge; one LE pulse after the last bit.
 - Program order reference (from datasheet): After power and OSCin valid, write R5 with RESET=1, then R15,R13,R10,R9,R8,R7,R6,R5,R4,R3,R2,R1,R0, wait ~20 ms, then write R0 again (or use the frequency-change sequence).
