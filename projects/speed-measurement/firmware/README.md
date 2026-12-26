# PIC18F45K22 – firmware archive

- main.c: extracted verbatim (line ending normalization only) from the final archived PIC18F45K22_Son_Kod.docx, dated 23 December 2026.
- oled.c, oled.h: unchanged from the preceding PIC18F45K22_Sabit10.zip library-based version. Comparing the archived main.c with the final document shows only the configured distance (200 → 50 mm) and limit (10 → 5 km/h) were changed.
- Original main-code document: ../docs/PIC18F45K22_Son_Kod.docx.

Target: PIC18F45K22, MPLAB X / XC8 2.46. Create a standalone MPLAB X project for this MCU, add main.c and oled.c as source files, oled.h as header, and configure the programmer. No new build or flash verification was performed while packaging this archive; it is reconstructed from the archived final main source and previous OLED library. Binary/HEX not provided.

RB0 / INT0: sensor 1; RB1 / INT1: sensor 2; RC2: red warning LED; RC3 / RC4: I2C SCL / SDA. Sensor digital output is active LOW. OLED I2C address is 0x3C.
