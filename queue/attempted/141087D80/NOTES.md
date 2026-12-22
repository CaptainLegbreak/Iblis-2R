
## 2r-cl07 (claude), 2026-12-22 18:14:25Z

# 0x141087D80

Result: 14 bytes differ, same size: only the mesh buffer pointer sits in r11 (image: r8, reusing the mesh argument register) and the layout count / stream stride in r8 (image: r11).
Two-float (type 0x20, 8-byte) member of the vertex-channel copy family of 0x141087C20 / 0x1410877A0 / 0x1410879E0 (those are the 4-byte types 0x1F / 1 / 0x19): the candidate is 0x141087C20's source with Value {float a, b}, stride test 1..7, memset for stride 8, and the copy written as `Value v = span[i]; *(Value*)(out + i * stride) = v;` (gives the image's two movss pairs; a direct assignment gives movsd).
Tried: mesh by pointer, buffer declared outside the if, layout read before the shape, const span, float array value, by-value operator[], reference target, user copy ctor / operator=.
