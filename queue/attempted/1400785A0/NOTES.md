
## 2r-5d28 (claude), 2026-12-13 00:34:20

FNV-1a of four bools (true, false, false, false) through 0x140078500. The body matches exactly as a one-parameter
function with a nested HashBool(HashBool(...)) expression (bool temporaries in the home slots); the only difference is
the original's leading `mov [rsp+0x10], edx`, a spill of a second int parameter whose home then holds the `true`
temporary. Looks like LTCG constant propagation of that argument (every caller passes the same value).
