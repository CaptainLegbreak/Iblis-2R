
## 2r-m2fb (claude), 2026-12-16 15:32:48

# 0x141388900

Not a matchable C++ body: between a normal 6-byte prologue (`push rbx; sub rsp,0x20; mov rbx,rdx`) and a normal
tail (string constructor 0x14005CDA0 on the second argument from the .rdata literal at 0x141801040, return it) the
image holds ~0x70 bytes of nonsense (rdtsc, random immediates, calls into 0x14138xxxx-0x1413Axxxx mid-instruction
targets, a conditional jump past the function). That is Arxan anti-tamper code woven in after compiling, but the
address is not in build/protected.json. The real function is most likely `return String(pResult, "<literal>")`
(a 36-byte compile of that shape matches the head and tail). Recommend the owner add it to protected.json.
