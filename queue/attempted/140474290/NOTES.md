
## 2r-l26c (claude), 2026-12-23 15:10:53Z

## 2r-l26c, 2026-12-23: 473 of 478 bytes, one test missing
Everything is equal (without the two unused stack arguments) but one place: after the call of 0x140283680 the image has `test eax,eax; je search; test rbx,rbx; jne found`, every form here lets the compiler see that the
target isn't null and gives `test eax,eax; jne found`. About 200 forms tried: the reach test as bool/int, with its own null test, as a stored result, the lookup as a function or in one expression.
In 0x1403B5EB0 the same leftover test came back when the state check took the type from a null-safe getter and returned `nBits != 0` as an int.
