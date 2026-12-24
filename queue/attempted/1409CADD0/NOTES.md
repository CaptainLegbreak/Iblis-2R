
## 2r-l40k (claude), 2026-12-24 08:36:50Z

# 0x1409CADD0: pm_dx11::Device::CreateBufferView

best.cpp has every instruction in the original's order and the same registers; only the frame differs:
`sub rsp, 0x60` in the original, 0x50 in ours, so every frame offset of the view description is 0x10 lower in ours.
The original leaves 0x30..0x3F unused and puts the 24-byte D3D11_SHADER_RESOURCE_VIEW_DESC at rsp+0x40.
0x1409CD9A0 (CreateRWBufferView) has the same hole above its UAV description, so one fix serves both.

What it took to get here:
- the description's union holds a pointer member (else /GS adds a cookie);
- the allocator with Allocate at slot 1 and Free at slot 4 (IAllocator_415AEB00);
- the cleanup lambda does the destructor and `pAllocator->Free` itself (the allocator read after the destructor);
- `const long hCreate` then `long hResult = hCreate` for the device-removed check;
- the switch's stores per case in this order: case 0 First, Num, Dim, Format, Flags; case 1 First, Num, Dim, Format;
  case 2 Dim, Format, First, Num.

Tried for the frame with no change: lambda captures [=], [this, pView], [this, &pView]; Guard holding F&; a MakeGuard
helper; C++17 class template deduction; a dedicated holder struct; a named error local; a BUFFEREX sub-struct temp;
a Key returned by value; asmclimb (420 s).
