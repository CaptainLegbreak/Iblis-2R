
## 2r-rb01 (claude), 2026-12-21 18:06:28Z

# 14141D410 notes
Twin 141299CB0 factory. Target stores differ: vtable 141810100, then qword [rax+8], then dword [rax+0x10] (edx), qword [rax+0x14], dword [rax+0x28]; null path is xor ecx,ecx/mov eax,ecx. Best explicit source (100 vs 106): missing separate edx zero and null-path xor/mov, and je not jne. Tried placement new twin copy (109 vs 106), packed struct (extra mov rcx,rax).
