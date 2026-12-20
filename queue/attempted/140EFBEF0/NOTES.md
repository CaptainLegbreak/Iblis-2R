# 140EFBEF0 append ids under a lock

Handed back before any real compile because the user asked all chats to stop; best.cpp is only a stub.
Plan: EnterCriticalSection at +0x250, then push each id from the list {pIds, nCount} onto the array at +0x278
(growth as 0x1407E9980's Ensure: n + 8 + n/2 with an overflow check, then 0x1407E47E0), placement new with its
null test, then a tail-called LeaveCriticalSection. The original pushes rdi and never uses it (unused callee-saved
save), so it may need the inlined-member trick in the lessons file.
