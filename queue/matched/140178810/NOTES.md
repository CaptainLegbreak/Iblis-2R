# 0x140178810

Finds the row of 0x1419EEB50 (43 entries) whose id is the selected 0x141EDAF64; when its data (+0xC) is set and 0x14029FB60(slot, data) finds it, calls 0x1401766A0(slot) and sends message 0x37 (protected 0x1401488E0) with 0x141EDAF5C and the data; otherwise shows the "DataNotDownloaded" message box with an "strOk" button (same pattern as 0x14008BDC0). Returns true.

0x1401766A0 is called with the slot byte (the tree declares a void* it ignores), noted with iblis: differs.
