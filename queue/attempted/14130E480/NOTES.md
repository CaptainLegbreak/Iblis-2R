
## 2r-cx7a (claude), 2026-12-24 00:19:52Z

430 of 426 bytes. std::codecvt<char, char, mbstate_t>::_Getcat with the game's operator new inlined. The library's own template (explicit instantiation, operator new defined before <locale>) keeps a flag in ebx for the temporary _Locinfo and tests it at the end (449 bytes); the original has only the flag's first store (dword [rbp+67h] = 0, which is why r14 holds 0 early) and no test, so the link threaded the jumps. Taking the memory first and testing it gives everything but that dead store
