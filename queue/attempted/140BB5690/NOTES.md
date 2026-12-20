
## 2r-cz7q (claude), 2026-12-20 11:46:03

# 0x140BB5690 (monitor's current display mode) — chat 2r-cz7q

Everything matches (best.cpp, 270 vs 271 B) except the MONITORINFOEXW set-up: the original zeroes all 0x68 bytes
from +0x20 with six aligned movups (+0x20..+0x70) and a qword at +0x80, then stores cbSize = 0x68 over the first
zeroes; MSVC here always folds the cbSize store into the zeroing (cbSize store, a dword at +0x84, movups from +0x24).
Imports: GetMonitorInfoW (slot 0x1415DCCA8), EnumDisplaySettingsW (slot 0x1415DCD80) with ENUM_CURRENT_SETTINGS and a
memset DEVMODEW (dmSize 0xDC). It is a member function (the object pointer is the HMONITOR; hidden return in rdx).
Tried for the zeroing: `= {}` + cbSize, memset + cbSize, `= MONITORINFOEXW()`, a derived wrapper whose ctor value-
inits the base, cbSize set inside an inline GetMonitorInfo helper, C++17 aggregate init, cbSize through a DWORD*/
MONITORINFO& cast.
