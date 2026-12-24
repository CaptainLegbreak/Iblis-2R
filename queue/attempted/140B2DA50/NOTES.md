
## 2r-l38k (claude), 2026-12-24 07:57:05Z

Byte-equal with a reviewed entry for arguments 7 and 8 (stack, [rsp+38h] and [rsp+40h]) of 0x140B372B0; asked in docs/handoff/verifier-requests.md.
Three things settled it: the operation's id is a one-member struct (as a plain integer the id and the operation swap rbx and rdi),
0x140B2E030 is noalias (the link knew it keeps no pointer to the result it returns by hidden pointer), and the frame has room for
the two arguments 0x140B372B0 never reads.
