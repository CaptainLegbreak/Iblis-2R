Byte twin of 0x140C18FB0 (only the callees and vtable differ): solve one, port to the other. COPY LOOP SOLVED: the
element is {generated message with _cached_size_ at +0x14 and protoc's SharedCtor, int nStatus} (see 0x140C18FB0).
36 bytes left, all from one choice: the original keeps nSize in rax (at the top and at the reload before the final
loop); ours puts it in rcx (this form: Erase(Begin()+n, End()) member + inline DefaultRange(first, last) helper) or
rdx (final loop written in place, 50 bytes). MSVC takes the register hint from the inlined call's parameter position,
so the original's form must give nSize/first a return-value (rax) hint. Tried about 150 combinations: size()/begin()/
end()/at() accessors, reference and iterator-struct helpers, count-based fill, Reserve inline or in place, C++17.
