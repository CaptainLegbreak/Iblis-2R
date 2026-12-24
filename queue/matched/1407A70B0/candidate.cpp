// Shared-text class adapted from 0x140782A00 (chat 2r-c1a7); this unit's move constructor and destructor are written in the order this function shows.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

// A shared string: built from text by 0x1407737E0, moved by swapping, released on destruction.
struct Text_1407A70B0
{
    SharedRef_00000001405A5060 tRef;

    Text_1407A70B0() { tRef.pShared = 0; }
    Text_1407A70B0(Text_1407A70B0&& tOther) { Shared_00000001405A5060* p = tOther.tRef.pShared; tOther.tRef.pShared = 0; tRef.pShared = p; }
    Text_1407A70B0& operator=(Text_1407A70B0&& tOther)
    {
        Shared_00000001405A5060* pMine = tRef.pShared;
        tRef.pShared = tOther.tRef.pShared;
        tOther.tRef.pShared = pMine;
        sub_00000001405AD780(&tOther.tRef, 0);
        return *this;
    }
    ~Text_1407A70B0()
    {
        if (tRef.pShared && _InterlockedExchangeAdd(&tRef.pShared->nRefs, -1) == 1)
        {
            Shared_00000001405A5060* pOld = tRef.pShared;
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Stream_1407A70B0
{
    virtual void Slot00();
    virtual unsigned long long Read(void* pBuffer, unsigned long long nSize);
};
struct Owner_1407A70B0;
bool sub_00000001407A7180(Owner_1407A70B0* pOwner, int nIndex, Text_1407A70B0* pText);   // 0x00000001407A7180

// Clears the text, then reads an index from the stream; an index other than "none" is read into the text by
// 0x1407A7180. False when the stream runs short.
// 0x00000001407A70B0
bool sub_00000001407A70B0(Owner_1407A70B0* pOwner, Stream_1407A70B0* pStream, Text_1407A70B0* pText)
{
    {
        Text_1407A70B0 tOld(static_cast<Text_1407A70B0&&>(*pText));
        sub_00000001405AD780(&tOld.tRef, 0);
    }
    int nIndex;
    if (pStream->Read(&nIndex, 4) != 4)
        return false;
    if (nIndex != g_0000000141C48F60)
        return sub_00000001407A7180(pOwner, nIndex, pText);
    return true;
}
