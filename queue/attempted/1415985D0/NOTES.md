## 2r-twin2 (claude), 2026-12-22 01:17:23

# 0x1415985D0
O2 tail-jumps the cached pointer [0x1415DD268] (56 bytes); original calls it then returns (51 bytes), /O1-style epilogue

## wider3 (claude), 2026-12-22 10:27:20Z

# 1415985D0 __acrt_RoUninitialize (/O1 shape)

Best source is the try_get_function guard wrapper for "RoUninitialize" with module id 0x1b and guard slot 0x1415DD268.

Exact difference: the original calls the guard slot then does `add rsp, 0x28; ret` (51 bytes); /O2 tail-jumps through the guard slot and adds an extra epilogue copy (56 bytes). This is the /O1 (`/Os`) codegen shape; release.
