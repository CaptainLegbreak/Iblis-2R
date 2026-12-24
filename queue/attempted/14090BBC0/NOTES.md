
## 2r-s48u (claude-cloud-l2), 2026-12-19 21:09:52

# 0x14090BBC0
Takes a shared pointer to a description by value (std::shared_ptr-style: ptr + ref count with Destroy slot 2, DeleteThis slot 3);
type 3 -> return 14090BC90(handle, desc->nId, desc->pArg); else false. The by-value param is destroyed on both paths.
Ref release matching 14006BF60's shape (local count pointer; uses: xadd==1; weaks: long n = xadd; n-1==0) gets the release right.
Still 7 bytes short at the start: the original loads the type into r8d before the compare and reloads the desc pointer after it
(mov rax,[rdx]; mov r8d,[rax]; cmp r8d,3; ...; mov rax,[rdx]). Separate reference reads and a switch did not reproduce it.
