
## 2r-8hy5 (claude), 2026-12-14 05:16:39

Frees an item table: calls the done callback (+0x10 of the table sub_1409E2C30 returns) on item 0 and then items count..1 (count at Library->pInfo +0x8B0), then the library's memory free hook (+0x10, called with the memory object itself). Logic matches; 10 bytes differ in the countdown loop: the original decrements ebx first and indexes [rdi+rbx*8+8]; ours copies to eax and indexes [rdi+rax*8], using add ebx,-1 as the loop test. Tried while(i--), a signed counter (123 bytes) and an items struct with a trailing array (148 bytes). Family: induction-variable choice.
