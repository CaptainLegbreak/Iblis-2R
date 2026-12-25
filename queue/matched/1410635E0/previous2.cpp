// Destructor: frees the owned buffer at +0xC0 (when +0xD0 says it is owned), then destroys the members in reverse order,
// the critical section at +0x80 included, and finishes with the base part at +0x08.
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Table_140138420
{
    char pad0[0x30];
};

extern void* g_00000001416CFD58[];   // 0x00000001416CFD58
struct Queue_141064120;
void sub_0000000141064120(Queue_141064120* pQueue);   // 0x0000000141064120
void sub_0000000140138420(Table_140138420* pTable);   // 0x0000000140138420
struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
struct Owner_141063D80
{
    ~Owner_141063D80();   // 0x0000000141063D80
};

struct Buffer_1410635E0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the buffer is not owned

    ~Buffer_1410635E0()
    {
        if (nHandle >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1410635E0
{
    void** volatile pVtbl;                  // 0x00
    char aBase[0x30];                       // 0x08
    char aMember38[0x28];                   // 0x38
    char aMember60[0x20];                   // 0x60
    CRITICAL_SECTION tLock;                 // 0x80
    char padA8[0x10];                       // 0xA8
    char aMemberB8[8];                      // 0xB8
    Buffer_1410635E0 tBuffer;               // 0xC0
};

// 0x00000001410635E0
void sub_00000001410635E0(Object_1410635E0* pThis)
{
    pThis->pVtbl = g_00000001416CFD58;
    pThis->tBuffer.~Buffer_1410635E0();
    ((Owner_141063D80*)(pThis->aMemberB8))->~Owner_141063D80();
    DeleteCriticalSection(&pThis->tLock);
    sub_000000014088F1C0((Map_14088F1C0*)pThis->aMember60);
    sub_0000000140138420((Table_140138420*)pThis->aMember38);
    sub_0000000141064120((Queue_141064120*)pThis->aBase);
}
