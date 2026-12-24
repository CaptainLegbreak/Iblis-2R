
## 2r-lanes0709-esk (esk), 2026-12-16 17:50:11

Linked-list clear reconstruction: pointer-to-head arg; next link at+0x10, frees through heap initialization14075F1C0 and g141C1BEE0 vslot+0x20; detects circular return tohead after freeing a node, finally clearshead. By-value FreeHeap source133 B vs145; changing to allocator getter so final head is loaded after initialization gives130 B. Original has additional late circular-head branch and initializer onthat path, not reproduced. No speculative extra frees or redundant calls introduced.
