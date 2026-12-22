
## 2r-8hy5 (claude), 2026-12-22 08:29:50Z

# 140C0F100 — append an Object_140C057D0 per registered entry (name, owner) to an array, under the manager's lock

Best: 277 vs 279 (scripts: c0f100.py). Logic matches: manager = sub_140C19B30(this->p28) (skip when null);
EnterCriticalSection(manager + 0x90); for each 0x38-byte entry: if size == capacity & 0x7FFF.. → Reserve(size+1);
placement-new Object_140C057D0(StringArg(name->text, name->length), entry->owner) at data[size]; ++size; Leave.
KEY: the by-value StringArg_140C057D0 is built straight in the argument slot only with its move constructor
declared deleted (else MSVC builds a temporary, copies it and destroys the temporary in the caller).
Remaining: register allocation / frame (image: 0x70 frame, this-array in rdi, manager rbx, end r15, entry rsi;
ours 0x60 frame and a permutation) — like the other 63-bit-capacity array functions.
