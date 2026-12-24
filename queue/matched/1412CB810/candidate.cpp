struct Object_1412CC270;
void sub_00000001412CC020(Object_1412CC270* pBuf);   // 0x00000001412CC020
extern const char g_000000014170CE38[];   // 0x000000014170CE38
extern const char g_000000014170CC98[];   // 0x000000014170CC98
extern const char g_000000014170CC90[];   // 0x000000014170CC90

// std::ios, the virtual base of the streams.
struct Ios_1412CB810
{
    const void* pVtbl;                      // 0x00
};
void sub_0000000141517038(Ios_1412CB810* pBase);   // 0x0000000141517038
// iblis: differs std::ios_base's destructor, here for the base as this unit has it

// std::istringstream as the toolset lays it out: what comes before the virtual base.
struct Stream_1412CB810
{
    const int* pVbtable;                    // 0x00

    __forceinline void SetBase(const void* pTheVtbl, int nOwnSize)
    {
        *reinterpret_cast<const void**>(reinterpret_cast<char*>(this) + pVbtable[1]) = pTheVtbl;
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + pVbtable[1] - 4) = pVbtable[1] - nOwnSize;
    }
    // The compiler passes its destructors the place of the virtual base.
    static __forceinline Stream_1412CB810* From(Ios_1412CB810* pBase) { return reinterpret_cast<Stream_1412CB810*>(reinterpret_cast<char*>(pBase) - 0x90); }
};

// std::istringstream's destructor with its virtual base (the compiler's ??_D), written out because the library's constructors and
// destructors of the bases are inlined.
// 0x00000001412CB810
void sub_00000001412CB810(Stream_1412CB810* pThis)
{
    Ios_1412CB810* const pBase = reinterpret_cast<Ios_1412CB810*>(reinterpret_cast<char*>(pThis) + 0x90);
    Stream_1412CB810::From(pBase)->SetBase(g_000000014170CE38, 0x90);
    sub_00000001412CC020(reinterpret_cast<Object_1412CC270*>(reinterpret_cast<char*>(pBase) - 0x80));
    Stream_1412CB810::From(pBase)->SetBase(g_000000014170CC98, 0x18);
    pBase->pVtbl = g_000000014170CC90;
    sub_0000000141517038(pBase);
}
