// Shared-text class adapted from 0x1407F3B20 (chat 2r-c1a7); this unit's move constructor and destructor are written in the order this function shows.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// A shared string: built from text by 0x1407E4900, moved by swapping, released on destruction.
struct Text_1408181D0
{
    SharedRef_0000000140614050 tRef;

    Text_1408181D0() { tRef.pShared = 0; }
    Text_1408181D0(Text_1408181D0&& tOther) { Shared_0000000140614050* p = tOther.tRef.pShared; tOther.tRef.pShared = 0; tRef.pShared = p; }
    Text_1408181D0& operator=(Text_1408181D0&& tOther)
    {
        Shared_0000000140614050* pMine = tRef.pShared;
        tRef.pShared = tOther.tRef.pShared;
        tOther.tRef.pShared = pMine;
        sub_000000014061D0E0(&tOther.tRef, 0);
        return *this;
    }
    ~Text_1408181D0()
    {
        if (tRef.pShared && _InterlockedExchangeAdd(&tRef.pShared->nRefs, -1) == 1)
        {
            Shared_0000000140614050* pOld = tRef.pShared;
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
};

extern int g_0000000141D38140;   // 0x0000000141D38140

struct Stream_1408181D0
{
    virtual void Slot00();
    virtual unsigned long long Read(void* pBuffer, unsigned long long nSize);
};
struct Owner_1408181D0;
bool sub_00000001408182A0(Owner_1408181D0* pOwner, int nIndex, Text_1408181D0* pText);   // 0x00000001408182A0

// Clears the text, then reads an index from the stream; an index other than "none" is read into the text by
// 0x1408182A0. False when the stream runs short.
// 0x00000001408181D0
bool sub_00000001408181D0(Owner_1408181D0* pOwner, Stream_1408181D0* pStream, Text_1408181D0* pText)
{
    {
        Text_1408181D0 tOld(static_cast<Text_1408181D0&&>(*pText));
        sub_000000014061D0E0(&tOld.tRef, 0);
    }
    int nIndex;
    if (pStream->Read(&nIndex, 4) != 4)
        return false;
    if (nIndex != g_0000000141D38140)
        return sub_00000001408182A0(pOwner, nIndex, pText);
    return true;
}
