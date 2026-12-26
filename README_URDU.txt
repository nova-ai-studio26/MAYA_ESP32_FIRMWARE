MAYA ESP32 Controller Firmware V1
=================================
Board target: ESP32-WROOM-32 / ESP32 Dev Module
Serial: 115200 baud, 8-N-1

یہ اصل firmware کا source code ہے۔ یہ ZIP ابھی compiled .bin نہیں ہے، اور خود سے بورڈ پر flash نہیں ہوتا۔

Firmware کیا کرتا ہے؟
- شروع ہوتے ہی: MAYA:READY ESP32_CONTROLLER_V1
- PING پر: MAYA:READY ESP32_CONTROLLER_V1
- GET_STATUS پر موجودہ output حالت بتاتا ہے۔
- LED_ON پر GPIO2 HIGH کرتا ہے اور MAYA:OK جواب دیتا ہے۔
- LED_OFF پر GPIO2 LOW کرتا ہے اور MAYA:OK جواب دیتا ہے۔

اہم ہارڈویئر احتیاط:
- GPIO2 صرف ابتدائی ٹیسٹ آؤٹ پٹ ہے؛ ہر ESP32 بورڈ کی built-in LED لازماً GPIO2 سے منسلک نہیں ہوتی۔
- بورڈ کی سرخ پاور LED کو firmware سے بند نہیں کیا جا سکتا۔
- پہلے صرف کم وولٹیج LED + مناسب resistor یا مناسب driver circuit سے ٹیسٹ کریں۔
- گھریلو 220V لائٹ کبھی بھی ESP32 پن سے براہ راست نہ جوڑیں۔ مناسب isolated relay اور ماہر wiring درکار ہے۔

Build:
PlatformIO استعمال کرتے ہوئے اس firmware/ فولڈر میں:
  pio run

اس سے build/esp32dev/firmware.bin بنے گا۔
Flash (USB serial port کی درست شناخت کے بعد):
  pio run -t upload

یہ upload کمانڈ اسی ماحول میں چلائیں جہاں PlatformIO کو ESP32 کے USB serial پورٹ تک اجازت ہو۔ Android/Termux میں USB permission اور serial port support الگ مسئلہ ہے؛ صرف esptool نصب ہونے سے flashing ممکن نہیں ہو جاتی۔

MAYA App protocol:
Commands newline-terminated ہیں: PING, GET_STATUS, LED_ON, LED_OFF
Replies MAYA:READY, MAYA:OK, MAYA:ERR سے شروع ہوتے ہیں۔
