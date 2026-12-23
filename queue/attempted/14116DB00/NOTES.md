# 14116DB00 (g002) released

Same five instructions as the original, but the register pick differs: ours loads the object
with `mov rcx,[rcx+8]; mov r8,rcx; mov rax,[rcx]`, while the original loads it with
`mov r8,[rcx+8]; mov rcx,r8; mov rax,[r8]`. The field load and indirect vtable call match.
