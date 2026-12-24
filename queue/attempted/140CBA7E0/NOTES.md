
## 2r-pty9 (claude), 2026-12-21 12:29:57Z

getline(stream, string) on the game's own stream classes: the stream reaches its base through the vbtable (offset at vbtable+4); base has the buffer at +8 and state at +0x10 (setstate ORs in bad=1 when there is no buffer). Not good -> setstate(fail); if good: clear the string, read with sgetc/sbumpc (buffer next +0x10, end +0x18, underflow slot 7, uflow slot 8) until EOF (setstate(eof)) or '\n' (consumed, return at once); each char is appended through the string reserve 0x14005CEA0. No char read -> setstate(fail).
candidate.cpp is the best try: 23 bytes differ, all register choice. The original reads the vbtable into rax (ours rcx) at the second state check and the buffer lookup, and its in-buffer sbumpc returns through edx then eax (ours ecx). Tried a real virtual base (adds null checks), snextc as a helper, a ternary sbumpc and a byte-offset vbtable read.
