
## 2r-7a4c (claude), 2026-12-13 07:03:30

# 0x140754910

Protobuf serializer for one fixed32 float field (tag 0x0D) then unknown fields via 0x140A6CCA0 (tail call). Original computes v>>8 and v>>16 into edx/ecx up front and stores bytes in order 0,1,3,2 through r8 = p+1. Tried byte stores in order, a WriteFloat helper returning p+4, and pre-shifted locals; register use and store order still differ.
