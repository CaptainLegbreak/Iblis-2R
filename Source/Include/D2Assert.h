#pragma once
// The retail D2R assert (build 91923), verified byte for byte by UNITS_GetRoom 0x140237CA0.
//
// The retail build compiles Blizzard's assert the way 1.14d did (Iblis-Codex's D2_ASSERT): no file, no line, no
// expression text, only the caller's return address, then exit(-1). D2R added a first argument (6, the error
// category) and passes 0 where 1.14d passed the line, so the assert line is not in the image and is not written:
//
//     D2_ASSERT(pUnit);
//
// 0x000000014074FF70 is a real function (`mov rax,[rsp]; ret`), not the _ReturnAddress() intrinsic.

extern "C" const char* __cdecl FOG_GetReturnAddress();                                              // 0x000000014074FF70
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine);   // 0x000000014074FB60
extern "C" [[noreturn]] void __cdecl exit(int nCode);                                               // 0x00000001414E7F88

#define D2_ASSERT(expr) if (!(expr)) { FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0); exit(-1); }
