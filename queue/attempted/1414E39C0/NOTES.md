
## 2r-8hy5 (claude), 2026-12-20 23:39:08

# 1414E39C0
Red-black tree subtree copy (std::map _Copy shape) for nodes of 0x70 bytes {parent, left, right, color byte, key
string at +0x20, value string at +0x48}: null source returns null; allocate (align 0x10, no null test), copy both
strings with sub_14005CDA0, set parent, recurse left and right, copy color. Needs `// iblis: std:c++17` for the
allocator slot load. Left (188 vs 201): register allocation; the original keeps parent in r14, source in rsi, this in
rbp, the node in rdi and also saves rbx (push r14 + four home-slot saves), ours uses rbp/rdi/rsi/rbx.
