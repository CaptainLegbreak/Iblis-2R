// Reports the state of a read to the owner's callback: in state 3 the bytes that are still unread are copied into a
// buffer handed along with it and count as read.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct IAllocator_415AEB00
{
    virtual void Unknown00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ByteRange_1400E84F0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pLast;    // 0x10
};

struct Vector_1400E8FB0
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;

    Vector_1400E8FB0() : pData(nullptr), nSize(0), nCapacity(0), bExternal(0) {}
    ~Vector_1400E8FB0()
    {
        if (!bExternal)
        {
            unsigned char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    ByteRange_1400E84F0 InsertGap(unsigned char* pWhere, unsigned long long nCount);   // 0x00000001400E8FB0
    void Insert(unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
    {
        ByteRange_1400E84F0 tGap = InsertGap(pWhere, pLast - pFirst);
        unsigned char* pMid = tGap.pEnd;
        unsigned long long nAssigned = pMid - tGap.pBegin;
        if (nAssigned)
        {
            memcpy(tGap.pBegin, pFirst, nAssigned);
            pFirst += nAssigned;
        }
        for (; pFirst != pLast; ++pFirst, ++pMid)
            *pMid = *pFirst;
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Result_1413ADAF0
{
    bool bMore;                             // 0x00
    int nState;                             // 0x04
};

struct FunctionImpl_1413ADAF0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Result_1413ADAF0* pResult, Vector_1400E8FB0* pData);
};

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_1413ADAF0
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImpl_1413ADAF0* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImpl_1413ADAF0*)(nValue & ~1ull) : (FunctionImpl_1413ADAF0*)this;
    }
};

struct Function_1413ADAF0
{
    Slot_1413ADAF0 tSlot;                   // 0x00

    Function_1413ADAF0(const Function_1413ADAF0& tOther)
    {
        tSlot.nValue = 1;
        sub_000000014007FF80(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    ~Function_1413ADAF0()
    {
        FunctionImpl_1413ADAF0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&tSlot);
        }
    }
    FunctionImpl_1413ADAF0* Get() { return tSlot.Get(); }
    void operator()(const Result_1413ADAF0& tResult, Vector_1400E8FB0& tData) { if (Get()) Get()->Invoke(&tResult, &tData); }
};

struct Reader_1413ADAF0
{
    char aUnknown00[0x40];
    Function_1413ADAF0 tCallback;           // 0x40
    char aUnknown68[0x90 - 0x68];
    unsigned char* pBuffer;                 // 0x90
    char aUnknown98[0xA8 - 0x98];
    unsigned long long nEnd;                // 0xA8
    unsigned long long nPosition;           // 0xB0

    void sub_00000001413ADAF0(int nState);
};

// 0x00000001413ADAF0
void Reader_1413ADAF0::sub_00000001413ADAF0(int nState)
{
    Vector_1400E8FB0 tData;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    if (nState == 3)
    {
        unsigned char* pB = pBuffer;
        unsigned char* p = pB + nPosition;
        unsigned char* e = pB + nEnd;
        tData.Insert(nullptr, p, e);
        nPosition = nEnd;
    }
    bool bMore = nState == 0 || nState == 1 || nState == 2;
    Result_1413ADAF0 tResult;
    tResult.bMore = bMore;
    tResult.nState = nState;
    Function_1413ADAF0 tCall(tCallback);
    tCall(tResult, tData);
}
