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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Table_140166900
{
    char pad0[0x30];
};

extern void* g_00000001417BD338[];   // 0x00000001417BD338
struct Queue_1410E83F0;
void sub_00000001410E83F0(Queue_1410E83F0* pQueue);   // 0x00000001410E83F0
void sub_0000000140166900(Table_140166900* pTable);   // 0x0000000140166900
struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
struct Owner_1410E8050
{
    ~Owner_1410E8050();   // 0x00000001410E8050
};

struct Buffer_1410E78B0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the buffer is not owned

    ~Buffer_1410E78B0()
    {
        if (nHandle >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1410E78B0
{
    void** volatile pVtbl;                  // 0x00
    char aBase[0x30];                       // 0x08
    char aMember38[0x28];                   // 0x38
    char aMember60[0x20];                   // 0x60
    CRITICAL_SECTION tLock;                 // 0x80
    char padA8[0x10];                       // 0xA8
    char aMemberB8[8];                      // 0xB8
    Buffer_1410E78B0 tBuffer;               // 0xC0
};

// 0x00000001410E78B0
void sub_00000001410E78B0(Object_1410E78B0* pThis)
{
    pThis->pVtbl = g_00000001417BD338;
    pThis->tBuffer.~Buffer_1410E78B0();
    ((Owner_1410E8050*)(pThis->aMemberB8))->~Owner_1410E8050();
    DeleteCriticalSection(&pThis->tLock);
    sub_0000000140900760((Map_140900760*)pThis->aMember60);
    sub_0000000140166900((Table_140166900*)pThis->aMember38);
    sub_00000001410E83F0((Queue_1410E83F0*)pThis->aBase);
}
