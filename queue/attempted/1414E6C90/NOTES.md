
## 2r-5d28 (claude), 2026-12-23 05:49:43Z

Stores rcx and rdx into their homes after sub rsp, reloads only rdx, then a real call: also tried locals and a two-member struct (volatile or not) that sit in the homes; either the tail jump or a larger frame comes out. Looks like library or unoptimised code.
