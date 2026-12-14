
## 2r-8hy5 (claude), 2026-12-14 09:38:31

# 141270010 protobuf IsInitialized (required bits 0 and 2, two repeated message fields)

Everything matches except 3 bytes: the rbx save is at rsp+0x10 in the original and rsp+0x08 in ours (home-slot placement family, same as 1411A8340 and 1411CCED0). The loop helper needs __forceinline, or the second loop stays a call.
