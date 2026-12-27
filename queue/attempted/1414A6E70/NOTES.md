
## 2r-uct3 (claude), 2026-12-27 09:55:33Z

Byte-equal apart from the ip2state offsets, which match.py leaves where they were when it removes the two dropped `xor edx, edx` before string::insert (0x1413B42F0, reviewed entry); it also takes the one-byte EH nop after the last call for padding. With both fixed (docs/handoff/lane12/ltcg_ip2state.patch, a proposal waiting for the owner) this source is EQUAL. Nothing to change in the source.

What settled the code: two views of string::append: the plain template declaration for the sums and a noalias one under its plain address behind operator+= ; the sums written as nested std::string( std::move( ... ) ); `const std::string& message = error.message_` for the middle one.
