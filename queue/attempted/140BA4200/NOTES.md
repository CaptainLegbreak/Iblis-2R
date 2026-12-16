
## 2r-m2f1 (claude), 2026-12-16 15:01:31

# 0x140BA4200: SMB1 request header builder

What it is: fills a 0x24-byte NetBIOS session header + SMB1 header (`"\xffSMB"` protocol dword at +4, command byte
at +8, flags 0x18 at +0xD, flags2 0x41 at +0xE, PIDHigh/PID from `sub_14150D910()`'s high/low 16 bits, TID from
`pConnection->p1B8->nTid` (+0x10), UID from `pConnection->p18` +0x6FC). Signature
`void f(Connection*, SmbHeader*, unsigned char nCommand, int nLength)`, packed header struct, inline `memset` (or `= {}`, same code).

Import slot 0x1415DD078: called with `nLength + 0x20`, result stored to the big-endian NetBIOS length. Other call
sites of the same slot (0x14081BFD1, 0x140B81745, 0x141340883) store its result to `sin_port` / `sin6_port` right after
writing the family (2 / 0x17), so it is `htons` (ws2_32; neighbour slot 0x1415DD098 is already `setsockopt`). The
candidate declares `extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short);`.

The only difference: callee-saved register assignment. The original puts the session pointer in rdi, the tree
pointer in rsi and the zero-extended command in rbx (header in rbp). Every variant we wrote gives the command the
third register (rsi or rdi) and the two pointers rbx + the other, so the byte store `mov [rbp+8], sil/dil` needs a
REX prefix: ours is 149 bytes, one longer; everything else (order, stores, the PID split, the epilogue) is identical.

Tried (none moved the command into rbx): both orders of the two pointer locals; no locals (keeps pConnection alive
instead); command copied to a local first; memset before the pointer loads; `*pHeader = {}`; stores reordered
(command/protocol before the htons call; tid before uid); uid/tid through short locals; an inline InitHeader helper
for the memset/length/flags part; `unsigned short` length; `int` command (gives `mov edi,r8d`); a member function
of Connection (with and without locals); NetBIOS + SMB split into two nested packed structs with an `&pPacket->tSmb`
local. Ideas left: a parameter the LTCG build dropped (a fifth argument, or the command used elsewhere in the
un-inlined original), a different owner type for the 0x18/0x1B8 pointers (e.g. reached through inline accessors
with their own temporaries), or C++17.
