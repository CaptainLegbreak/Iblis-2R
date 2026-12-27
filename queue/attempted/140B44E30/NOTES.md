
## 2r-uct3 (claude), 2026-12-27 15:15:33Z

The Windows SDK 10.0.19041 header cppwinrt/winrt/base.h is the version in the image (string "C++/WinRT version:2.0.190620.2"). Built without /EH and with _HAS_EXCEPTIONS 0 (type names .?AVexception@stdext@@).
Typed catch blocks need build/config.json known_symbols "??_7type_info@@6B@" = 0x000000014155A290 (needs the owner's yes). With it in a private copy only catch$2 differs: the original aligns the strlen loop with a 3-byte nop.
