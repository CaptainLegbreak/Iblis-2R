struct Object_1413578A0;
void sub_0000000141357650(Object_1413578A0* pBuf);   // 0x0000000141357650
extern const char g_00000001417FAA38[];   // 0x00000001417FAA38
extern const char g_00000001417FAC20[];   // 0x00000001417FAC20
extern const char g_00000001417FAA30[];   // 0x00000001417FAA30

// std::ios, the virtual base of the streams.
struct Ios_141356F40
{
    const void* pVtbl;                      // 0x00
};
void sub_00000001415A56F8(Ios_141356F40* pBase);   // 0x00000001415A56F8
// iblis: differs std::ios_base's destructor, here for the base as this unit has it

// std::ostringstream as the toolset lays it out: what comes before the virtual base.
struct Stream_141356F40
{
    const int* pVbtable;                    // 0x00

    __forceinline void SetBase(const void* pTheVtbl, int nOwnSize)
    {
        *reinterpret_cast<const void**>(reinterpret_cast<char*>(this) + pVbtable[1]) = pTheVtbl;
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + pVbtable[1] - 4) = pVbtable[1] - nOwnSize;
    }
    // The compiler passes its destructors the place of the virtual base.
    static __forceinline Stream_141356F40* From(Ios_141356F40* pBase) { return reinterpret_cast<Stream_141356F40*>(reinterpret_cast<char*>(pBase) - 0x88); }
};

// std::ostringstream's destructor with its virtual base (the compiler's ??_D), written out because the library's constructors and
// destructors of the bases are inlined.
// 0x0000000141356F40
void sub_0000000141356F40(Stream_141356F40* pThis)
{
    Ios_141356F40* const pBase = reinterpret_cast<Ios_141356F40*>(reinterpret_cast<char*>(pThis) + 0x88);
    Stream_141356F40::From(pBase)->SetBase(g_00000001417FAA38, 0x88);
    sub_0000000141357650(reinterpret_cast<Object_1413578A0*>(reinterpret_cast<char*>(pBase) - 0x80));
    Stream_141356F40::From(pBase)->SetBase(g_00000001417FAC20, 0x10);
    pBase->pVtbl = g_00000001417FAA30;
    sub_00000001415A56F8(pBase);
}
