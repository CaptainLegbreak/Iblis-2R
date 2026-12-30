#include <atomic>
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
inline void FreeMemory(void* pMemory) { sub_0000000140B3AC60()->Free(pMemory); }
struct Text_1413218B0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aLocal[0x10];                      // 0x18

    unsigned int GetLength() const { return static_cast<unsigned int>(nLength); }
    ~Text_1413218B0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
            FreeMemory(pData);
    }
};
struct Source_141321F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pItem);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual Text_1413218B0 GetName();       // slot 8 (+0x40)
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern std::atomic<bool> g_0000000141D205DA;   // 0x0000000141D205DA
extern int g_0000000141D205DC;   // 0x0000000141D205DC
#pragma pack(push, 1)
struct Hello_1413218B0
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    unsigned short n02;                     // 0x02
    unsigned short n04;                     // 0x04
    int n06;                                // 0x06
    int n0A;                                // 0x0A
    int n0E;                                // 0x0E
    int n12;                                // 0x12
    int n16;                                // 0x16
    int n1A;                                // 0x1A
    unsigned char n1E;                      // 0x1E
    unsigned short nNameLength;             // 0x1F
    char aName[1];                          // 0x21
};
#pragma pack(pop)
struct Message_141321A40;
void* sub_0000000141321590(unsigned char nType, unsigned char nWait, unsigned int nSize, Message_141321A40** ppData, int* pIndex);   // 0x0000000141321590
// iblis: differs a kind and not a yes or no
bool sub_00000001413216E0(void* pItem, int nIndex);   // 0x00000001413216E0
// iblis: differs the result, which this caller reads
void sub_0000000141321AD0(int* pFirst, int* pSecond, int* pThird, unsigned char* pFourth);   // 0x0000000141321AD0

// Sends the first message with the name and the version through the source.
// 0x00000001413218B0
bool sub_00000001413218B0()
{
    if (!g_0000000141D205DA)
        return false;
    bool bSent = false;
    const Text_1413218B0 tName = g_0000000141D21388->GetName();
    unsigned int nLength = tName.GetLength();
    int nIndex = 0;
    Hello_1413218B0* pHello = nullptr;
    void* pItem = sub_0000000141321590(1, 3, nLength + 33, reinterpret_cast<Message_141321A40**>(&pHello), &nIndex);
    if (!pItem)
    {
        bSent = false;
        return bSent;
    }
    int nFirst;
    int nSecond;
    int nThird;
    unsigned char nFourth;
    sub_0000000141321AD0(&nFirst, &nSecond, &nThird, &nFourth);
    Hello_1413218B0* const p = pHello;
    p->n12 = nFirst;
    p->n16 = nSecond;
    p->n1A = nThird;
    p->n1E = nFourth;
    p->n04 = 27;
    p->n06 = g_0000000141D205DC;
    *reinterpret_cast<int*>(p) = 0x10201;
    p->n0E = 0;
    p->n0A = 0;
    p->nNameLength = static_cast<unsigned short>(nLength);
    memcpy(p->aName, tName.pData, p->nNameLength);
    bSent = sub_00000001413216E0(pItem, nIndex);
    g_0000000141D21388->Release(pItem);
    return bSent;
}
