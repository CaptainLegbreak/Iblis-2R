
## 2r-8hy5 (claude), 2026-12-20 23:35:03

# 140BBECB0
Constructor-like init (+0 = 0, +8 = 0xAABBCCDD magic, +0xC = arg, +0x10 = 0) that calls two linker import thunks
(0x1415A6141 on &+0x10, and 0x1415A613B(arg, 0, 0) when that left it null), then calls the object at +0x10
(vtbl+0x20 with this), queries an interface with IID 0x141788DB0 (vtbl+0), calls vtbl+0x28(0) on it and releases it
through sub_140BBEC50. The thunks' import names are unknown (look like a COM-style factory); not attempted.
