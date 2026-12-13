
## 2r-7a4c (claude), 2026-12-13 23:14:30

# Notes

Protobuf Clear(): the ZR_ memset for the two scalars and the has-bits memset give the original's zero-register stores,
and the code is the same length. Only rdi's save slot differs: the original saves it at [rsp+0x38] (rdx's home slot),
ours at [rsp+0x30]. Tried a second (unused) parameter and the unknown-field loop as an inline ClearFallback helper:
neither moved the slot.
