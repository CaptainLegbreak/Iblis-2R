
## 2r-8hy5 (claude), 2026-12-21 01:55:05Z

# 14139CBA0 notes (2r-8hy5)
std::basic_filebuf<char> destructor (MSVC STL layout as in 14139D070, plus _Set_eback @0x88, _Set_egptr @0x90):
vtable 141802B48; if (_Myfile) _Reset_back(); if (_Closef) close() (= if file: _Endwrite 14139CF80, fclose;
then _Init(nullptr, _Closecl) with _Myfile stored before _State, as the STL writes it); tail call to the
streambuf dtor 1413578A0.
Only difference left: the original loads _Stinit (g_141F71B00) before the three setg stores; ours loads it after
them (the matcher reports it as the reloc at +0xCB). Hand-scheduling the load through a local disturbs the
register choice (12 bytes).
