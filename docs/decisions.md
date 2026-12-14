# Decision log

Newest at the bottom. Records what was decided and by whom.

## 2026-11-21

- Scope: demo firmware with supervised blinking actuator LED. Not certified.
- Hardware facts confirmed from project files: 2 LEDs (P010, P011), 16 KB flash, 2 KB RAM.
- Button is S1 (observed by me on the board).
- Safe state = actuator off (my decision), plus fault code on LED2. Red/green indication rejected as primary safe state because it depends on possibly failed software.
- Fault tolerant time 1 s (my assumption, reasoning: people react slower than machines).
- Independent cutoff idea (fuse/breaker, mine) maps to the IWDT watchdog.
- Environment/obstacle interlock is out of scope (no sensors), recorded as assumption A-02.
- Clock monitor not found in the manual by me: assume missing, use a software check, confirm by a final search.

## 2026-12-14

- The board layer (HAL) lives in `Blink_Project/src/hal`. Only it calls FSP, `safety/` stays free of FSP.
- The safety sources are built as one translation unit (`src/safety_build.c`) with three shim headers in `src/`. The safety sources include headers by bare name and the e2 build has no include path for `safety/include`. This avoids editing `.cproject`.
- LED polarity is an unconfirmed constant (`HAL_LED_ON_LEVEL`). It is flipped in one place if the board shows the opposite.
- Button polarity is unknown, so "pressed" means "differs from the level at boot".
- A fault injection demo hook (button flips one bit of the protected counter) sits behind `SM_FAULT_INJECTION_DEMO`. It is test-only and must be removed for any real use.
- `sm_check_image` is not wired in: no stored expected CRC exists yet.
- Open, owner to do: SR-02, and confirming IWDT, CRC and CAC in the hardware manual.
