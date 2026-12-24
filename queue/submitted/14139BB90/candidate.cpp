struct FileBuf_14139CBA0;
void sub_000000014139CBA0(FileBuf_14139CBA0* pBuf);   // 0x000000014139CBA0
extern const char g_0000000141802B40[];   // 0x0000000141802B40
extern const char g_00000001417FAC20[];   // 0x00000001417FAC20
extern const char g_00000001417FAA30[];   // 0x00000001417FAA30

// std::ios, the virtual base of the streams.
struct Ios_14139BB90
{
    const void* pVtbl;                      // 0x00
};
void sub_00000001415A56F8(Ios_14139BB90* pBase);   // 0x00000001415A56F8
// iblis: differs std::ios_base's destructor, here for the base as this unit has it

// std::ofstream as the toolset lays it out: what comes before the virtual base.
struct Stream_14139BB90
{
    const int* pVbtable;                    // 0x00

    __forceinline void SetBase(const void* pTheVtbl, int nOwnSize)
    {
        *reinterpret_cast<const void**>(reinterpret_cast<char*>(this) + pVbtable[1]) = pTheVtbl;
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + pVbtable[1] - 4) = pVbtable[1] - nOwnSize;
    }
    // The compiler passes its destructors the place of the virtual base.
    static __forceinline Stream_14139BB90* From(Ios_14139BB90* pBase) { return reinterpret_cast<Stream_14139BB90*>(reinterpret_cast<char*>(pBase) - 0xA8); }
};

// std::ofstream's destructor with its virtual base (the compiler's ??_D), written out because the library's constructors and
// destructors of the bases are inlined.
// 0x000000014139BB90
void sub_000000014139BB90(Stream_14139BB90* pThis)
{
    Ios_14139BB90* const pBase = reinterpret_cast<Ios_14139BB90*>(reinterpret_cast<char*>(pThis) + 0xA8);
    Stream_14139BB90::From(pBase)->SetBase(g_0000000141802B40, 0xA8);
    sub_000000014139CBA0(reinterpret_cast<FileBuf_14139CBA0*>(reinterpret_cast<char*>(pBase) - 0xA0));
    Stream_14139BB90::From(pBase)->SetBase(g_00000001417FAC20, 0x10);
    pBase->pVtbl = g_00000001417FAA30;
    sub_00000001415A56F8(pBase);
}
