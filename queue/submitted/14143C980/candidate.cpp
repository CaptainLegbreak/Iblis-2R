// Reports the state of a read to the owner's callback: in state 3 the bytes that are still unread are copied into a
// buffer handed along with it and count as read.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct IAllocator_415AEB00
{
    virtual void Unknown00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ByteRange_140104BA0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pLast;    // 0x10
};

struct Vector_140105660
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;

    Vector_140105660() : pData(nullptr), nSize(0), nCapacity(0), bExternal(0) {}
    ~Vector_140105660()
    {
        if (!bExternal)
        {
            unsigned char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    ByteRange_140104BA0 InsertGap(unsigned char* pWhere, unsigned long long nCount);   // 0x0000000140105660
    void Insert(unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
    {
        ByteRange_140104BA0 tGap = InsertGap(pWhere, pLast - pFirst);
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Result_14143C980
{
    bool bMore;                             // 0x00
    int nState;                             // 0x04
};

struct FunctionImpl_14143C980
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Result_14143C980* pResult, Vector_140105660* pData);
};

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14143C980
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImpl_14143C980* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImpl_14143C980*)(nValue & ~1ull) : (FunctionImpl_14143C980*)this;
    }
};

struct Function_14143C980
{
    Slot_14143C980 tSlot;                   // 0x00

    Function_14143C980(const Function_14143C980& tOther)
    {
        tSlot.nValue = 1;
        sub_000000014008F8C0(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    ~Function_14143C980()
    {
        FunctionImpl_14143C980* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)&tSlot);
        }
    }
    FunctionImpl_14143C980* Get() { return tSlot.Get(); }
    void operator()(const Result_14143C980& tResult, Vector_140105660& tData) { if (Get()) Get()->Invoke(&tResult, &tData); }
};

struct Reader_14143C980
{
    char aUnknown00[0x40];
    Function_14143C980 tCallback;           // 0x40
    char aUnknown68[0x90 - 0x68];
    unsigned char* pBuffer;                 // 0x90
    char aUnknown98[0xA8 - 0x98];
    unsigned long long nEnd;                // 0xA8
    unsigned long long nPosition;           // 0xB0

    void sub_000000014143C980(int nState);
};

// 0x000000014143C980
void Reader_14143C980::sub_000000014143C980(int nState)
{
    Vector_140105660 tData;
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
    Result_14143C980 tResult;
    tResult.bMore = bMore;
    tResult.nState = nState;
    Function_14143C980 tCall(tCallback);
    tCall(tResult, tData);
}
