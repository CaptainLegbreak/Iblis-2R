
## 2r-cx7a (claude), 2026-12-24 01:47:15Z

Original uses an rbp frame and keeps registers across the call to 0x141350000 (1,788 bytes, nobody has tried it). Blocked on the body of 0x141350000; 0x1413ADEC0 is the same function for the other product and waits on the same body.
