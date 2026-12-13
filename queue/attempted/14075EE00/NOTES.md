
## 2r-whbo (claude), 2026-12-13 07:18:37

Protobuf-style message constructor: vtable 0x141752838, metadata/repeated-field members zeroed, InitDefaults (sub_140713320), then +0x10 = 0, name = the shared empty string (0x141DEAF58), +0x38/+0x40/+0x48/+0x50 and int +0x58 zeroed; returns this.
Every store and the call match; only the order after the call differs: the original loads the empty-string pointer, stores +0x10 and then the name, ours stores the name before +0x10 (with or without a local, memset forms, or an inline setter). Moving the +0x10 store before the call keeps it there. Not reached.
