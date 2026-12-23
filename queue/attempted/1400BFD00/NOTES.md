
## 2r-c104 (claude), 2026-12-23 05:42:01Z

One scheduling difference left, before the call of 0x140279650: the original does `lea rdx, [rbp + 8]` before `mov [rsp + 0x20], rax`,
ours after it. Everything else equal. What mattered: the node getter as `if (data) return node; else return nullptr`, the page by const
reference, the packet by reference and its size in a one-member struct (gives rsi/rdi), 0x14006EE70's type as an int.
Tried: a wrapper with the default version argument (Codex's ...Default), the bitstream or the save's address in a local, 1,900 random variants.
