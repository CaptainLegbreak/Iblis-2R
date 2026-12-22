
## 2r-m2zg (claude), 2026-12-22 12:52:54Z

Everything is equal except the unread argument 3 (r9) of 0x14035D020, which its call sites never set: our compiler emits `xor r9d, r9d` in each of the
four copies of the call and orders the neighbouring setups around it. Removing the xor alone (as build/ltcg_dropped_args.json would) leaves the order of
`mov r8b, 0xC` / `mov [rsp+20h], edx` / `mov rcx, r10` different. The accessors' form matters: nested `if (item) { if (!data) return x; return data->n; }`.
