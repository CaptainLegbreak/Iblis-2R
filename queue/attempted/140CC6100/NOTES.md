
## 2r-iale (claude), 2026-12-21 21:47:15Z

# 0x140CC6100

Saved best.cpp is 191 bytes on both sides with 31 differing bytes. The first difference is at +0x4E (ours 33 D2, original 48 BA). The final alternate source had 34 differing bytes starting at +0x4F. The original loads the inline string capacity into RDX before storing the derived vtable. MSVC stores the vtable first and uses RAX for the capacity. The store group at +0xAD0 to +0xAE0 is reordered. Based on 0x140D37B90 with the 0xB10 layout and 0x140CBE440 base call. Tested field initialization orders, a separate placement-constructed string, bitfields and compiler barriers. The saved version isolates the flag and integer stores after the inline string initialization.
