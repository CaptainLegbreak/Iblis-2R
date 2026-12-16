// 0x00000001401AC2B0  releases the shared handle of every entry in the global table

extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_1401AC2B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;
    long volatile nWeaks;
};

struct Handle_140CA7240
{
    void* pObject;
    RefCount_1401AC2B0* pRef;

    void Reset()
    {
        RefCount_1401AC2B0* pOld = pRef;
        pObject = nullptr;
        pRef = nullptr;
        if (pOld && _InterlockedDecrement(&pOld->nUses) == 0)
        {
            pOld->Destroy();
            if (_InterlockedDecrement(&pOld->nWeaks) == 0)
                pOld->DeleteThis();
        }
    }
};

#pragma pack(push, 4)
struct Entry_00000001419EBAE0
{
    Handle_140CA7240 tHandle;
    int aUnknown[9];
};
#pragma pack(pop)

void sub_00000001401AD190();   // 0x00000001401AD190
void sub_000000014064C440(Handle_140CA7240* pHandle);   // 0x000000014064C440

extern Entry_00000001419EBAE0* g_00000001419EBAE0;   // 0x00000001419EBAE0
// iblis: differs this is the data pointer of that array, typed with the 0x34-byte entries this loop indexes
extern unsigned long long g_00000001419EBAE8;   // 0x00000001419EBAE8
extern int g_0000000141EDB0E4;   // 0x0000000141EDB0E4

// 0x00000001401AC2B0
void sub_00000001401AC2B0()
{
    if (!g_0000000141EDB0E4)
        return;

    sub_00000001401AD190();
    for (unsigned long long i = 0; i < g_00000001419EBAE8; ++i)
    {
        Entry_00000001419EBAE0* pEntry = &g_00000001419EBAE0[i];
        sub_000000014064C440(&pEntry->tHandle);
        pEntry->tHandle.Reset();
    }
    g_0000000141EDB0E4 = 0;
}
