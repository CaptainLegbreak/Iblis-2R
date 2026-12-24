// Reads the pending text and, when there is some, stores it; then pushes the current value onto the shared queue
// under its lock.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Payload_140BB2AB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit: storage not owned
    char aBuffer[16];
    Payload_140BB2AB0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    ~Payload_140BB2AB0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
bool sub_00000001410DC0C0(void* pSource, Payload_140BB2AB0* pText);   // 0x00000001410DC0C0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Element_14050FB70;
struct Deque_14050FB70;
Element_14050FB70* sub_000000014050FB70(Deque_14050FB70* pThis);   // 0x000000014050FB70
struct Queue_1410C4270
{
    char aUnk00[0x20];
    char tLock[0x8];                        // 0x20 SRWLOCK
};
struct Object_1410C4270
{
    char aUnk00[0x38];
    Queue_1410C4270* pQueue;                // 0x38
    char aUnk40[0x8];
    char tSource[0x28];                     // 0x48
    void* pText;                            // 0x70
    char aUnk78[0x8];
    int nValue;                             // 0x80
};
// 0x00000001410C4270
void sub_00000001410C4270(Object_1410C4270* pThis)
{
    Payload_140BB2AB0 tText;
    if (sub_00000001410DC0C0(pThis->tSource, &tText))
        ((String_1400357E0*)(pThis->pText))->assign(tText.pData, tText.nSize);
    Queue_1410C4270* pQueue = pThis->pQueue;
    AcquireSRWLockExclusive(pQueue->tLock);
    *reinterpret_cast<int*>(sub_000000014050FB70(reinterpret_cast<Deque_14050FB70*>(pThis->pQueue))) = pThis->nValue;
    ReleaseSRWLockExclusive(pQueue->tLock);
}
