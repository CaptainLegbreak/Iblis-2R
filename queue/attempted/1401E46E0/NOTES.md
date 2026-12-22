
## 2r-8hy5 (claude), 2026-12-22 03:43:51Z

# 0x1401E46E0 notes (2r-8hy5)

Add-if-absent on the int->owned object map at this+8 (emplace is 0x140166E00, source in queue/submitted): when the
buckets exist and the key is found, return (the object is left alone); otherwise emplace with an owner holding the
object (it sits in the object parameter's home slot) and delete it if emplace did not take it.
candidate.cpp is 188 bytes vs 193: everything but the end matches. The original tail-jumps the deleting destructor
(`add rsp,0x48; jmp [rax]`) and stores the key into r8's home slot inside the body; ours spills the key at entry
and calls the destructor then returns. Tried temporaries for the owner and the key, a const key, an inner scope and
putting the emplace inside the if.
