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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Payload_140C2D9A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit: storage not owned
    char aBuffer[16];
    Payload_140C2D9A0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    ~Payload_140C2D9A0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
bool sub_0000000141160780(void* pSource, Payload_140C2D9A0* pText);   // 0x0000000141160780
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct Element_14057E580;
struct Deque_14057E580;
Element_14057E580* sub_000000014057E580(Deque_14057E580* pThis);   // 0x000000014057E580
struct Queue_1411488B0
{
    char aUnk00[0x20];
    char tLock[0x8];                        // 0x20 SRWLOCK
};
struct Object_1411488B0
{
    char aUnk00[0x38];
    Queue_1411488B0* pQueue;                // 0x38
    char aUnk40[0x8];
    char tSource[0x28];                     // 0x48
    void* pText;                            // 0x70
    char aUnk78[0x8];
    int nValue;                             // 0x80
};
// 0x00000001411488B0
void sub_00000001411488B0(Object_1411488B0* pThis)
{
    Payload_140C2D9A0 tText;
    if (sub_0000000141160780(pThis->tSource, &tText))
        ((String_140035890*)(pThis->pText))->assign(tText.pData, tText.nSize);
    Queue_1411488B0* pQueue = pThis->pQueue;
    AcquireSRWLockExclusive(pQueue->tLock);
    *reinterpret_cast<int*>(sub_000000014057E580(reinterpret_cast<Deque_14057E580*>(pThis->pQueue))) = pThis->nValue;
    ReleaseSRWLockExclusive(pQueue->tLock);
}
