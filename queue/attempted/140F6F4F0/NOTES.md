
## 2r-uct3 (claude), 2026-12-19 22:12:44

# 0x140F6F4F0 notes (2r-uct3)

Best source: work/140F6F4F0/candidate.cpp (registration in the root base constructor, a field base at +8, then the vtable and the members at +0x38).

Two differences remain:
- The original calls 0x1407EEF60 without setting rcx. Its first parameter is unused, so LTCG dropped the setup; ours emits `xor ecx, ecx`. The dropped-argument list never covers rcx.
- Ours merges the zero stores at +0x08 and +0x0C into one qword store; the original keeps two dword stores.
0x140F6F260 is still open and is declared here as `long long (void*)`.
