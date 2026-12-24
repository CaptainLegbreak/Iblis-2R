struct FileBuf_14130DD40;
void sub_000000014130DD40(FileBuf_14130DD40* pBuf);   // 0x000000014130DD40
extern const char g_0000000141715B40[];   // 0x0000000141715B40
extern const char g_000000014170CE40[];   // 0x000000014170CE40
extern const char g_000000014170CC90[];   // 0x000000014170CC90

// std::ios, the virtual base of the streams.
struct Ios_14130CD30
{
    const void* pVtbl;                      // 0x00
};
void sub_0000000141517038(Ios_14130CD30* pBase);   // 0x0000000141517038
// iblis: differs std::ios_base's destructor, here for the base as this unit has it

// std::ofstream as the toolset lays it out: what comes before the virtual base.
struct Stream_14130CD30
{
    const int* pVbtable;                    // 0x00

    __forceinline void SetBase(const void* pTheVtbl, int nOwnSize)
    {
        *reinterpret_cast<const void**>(reinterpret_cast<char*>(this) + pVbtable[1]) = pTheVtbl;
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + pVbtable[1] - 4) = pVbtable[1] - nOwnSize;
    }
    // The compiler passes its destructors the place of the virtual base.
    static __forceinline Stream_14130CD30* From(Ios_14130CD30* pBase) { return reinterpret_cast<Stream_14130CD30*>(reinterpret_cast<char*>(pBase) - 0xA8); }
};

// std::ofstream's destructor with its virtual base (the compiler's ??_D), written out because the library's constructors and
// destructors of the bases are inlined.
// 0x000000014130CD30
void sub_000000014130CD30(Stream_14130CD30* pThis)
{
    Ios_14130CD30* const pBase = reinterpret_cast<Ios_14130CD30*>(reinterpret_cast<char*>(pThis) + 0xA8);
    Stream_14130CD30::From(pBase)->SetBase(g_0000000141715B40, 0xA8);
    sub_000000014130DD40(reinterpret_cast<FileBuf_14130DD40*>(reinterpret_cast<char*>(pBase) - 0xA0));
    Stream_14130CD30::From(pBase)->SetBase(g_000000014170CE40, 0x10);
    pBase->pVtbl = g_000000014170CC90;
    sub_0000000141517038(pBase);
}
