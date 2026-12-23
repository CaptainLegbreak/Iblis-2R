#include <string.h>
struct String_140B30230
{
    unsigned long long nTag;
    char aData[24];
    String_140B30230(String_140B30230&&);   // 0x0000000140B30230
};

struct Adapter_140B494E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p);
};
struct SocketArray_140B44310;
void sub_0000000140B1BA90(SocketArray_140B44310* pArray, unsigned int nMinCapacity);   // 0x0000000140B1BA90

struct PointerArray_140B3B4B0
{
    Adapter_140B494E0* pOwner;      // 0x00
    const void** pData;             // 0x08
    unsigned int nCount;            // 0x10
    unsigned int nCapacity;         // 0x14

    PointerArray_140B3B4B0(PointerArray_140B3B4B0&& rOther)
    {
        pOwner = rOther.pOwner;
        pData = nullptr;
        nCount = 0;
        nCapacity = 0;
        sub_0000000140B1BA90(reinterpret_cast<SocketArray_140B44310*>(this), 0);
        if (pOwner == rOther.pOwner)
        {
            pOwner->Free(pData);
            pData = rOther.pData;
            nCount = rOther.nCount;
            nCapacity = rOther.nCapacity;
            rOther.pData = nullptr;
            rOther.nCount = 0;
            rOther.nCapacity = 0;
        }
        else
        {
            sub_0000000140B1BA90(reinterpret_cast<SocketArray_140B44310*>(this), rOther.nCount);
            const void** p = pData;
            unsigned long long n = rOther.nCount;
            if (n)
                memcpy(p, rOther.pData, n * sizeof(void*));
            pData = p;
            nCount = rOther.nCount;
        }
    }
};

struct Entry_140B494E0
{
    String_140B30230 tName;                 // 0x00
    String_140B30230 tPath;                 // 0x20
    String_140B30230 tKey;                  // 0x40
    String_140B30230 tHash;                 // 0x60
    int n80;                                // 0x80
    int n84;                                // 0x84
    unsigned char b88;                      // 0x88
    PointerArray_140B3B4B0 tParts;          // 0x90

    Entry_140B494E0(Entry_140B494E0&& rOther);
};

// Move constructor.
// 0x0000000140B494E0
Entry_140B494E0::Entry_140B494E0(Entry_140B494E0&& rOther)
    : tName(static_cast<String_140B30230&&>(rOther.tName)),
      tPath(static_cast<String_140B30230&&>(rOther.tPath)),
      tKey(static_cast<String_140B30230&&>(rOther.tKey)),
      tHash(static_cast<String_140B30230&&>(rOther.tHash)),
      n80(rOther.n80),
      n84(rOther.n84),
      b88(rOther.b88),
      tParts(static_cast<PointerArray_140B3B4B0&&>(rOther.tParts))
{
}
