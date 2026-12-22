// Adds a callback to a locked id-keyed handler table and returns a blz::function that removes it again; an empty
// callback gives back an empty function.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct _RTL_CRITICAL_SECTION_1410FCC70 { unsigned char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION_1410FCC70* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION_1410FCC70* pSection);

struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct UIntHashNode_14008B260
{
    UIntHashNode_14008B260* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Entry_1410FD660
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
    ~Entry_1410FD660()
    {
        Slot_14008F8C0* pSlot = (Slot_14008F8C0*)aPayload;
        IPayload_14008F8C0* pObject = pSlot->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)pSlot);
        }
    }
};
struct Iterator_1410FD660
{
    UIntHashNode_14008B260* pNode;                  // 0x00
    UIntHashNode_14008B260** ppBucket;              // 0x08
    UIntHashNode_14008B260** ppEnd;                 // 0x10
};
struct InsertResult_1410FD660
{
    Iterator_1410FD660 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};
struct HashSet_1410FD660 : UIntHashTable_14008B260
{
    InsertResult_1410FD660 sub_00000001410FD660(const Entry_1410FD660& tEntry);   // 0x00000001410FD660
};

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

struct EmptyFunctionImpl_141798A38 : FunctionImplBase
{
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014005F410
	void GetTypeInfo() override;   // 0x000000014006C580
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140CE9B40
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140CE9B40
	void* GetCallable() override;   // 0x000000014005F300
};

struct HandlerTable_1410FCC70;

struct Captures16_1410ECC10
{
	HandlerTable_1410FCC70* pTable;     // +0x00
	unsigned int nId;                   // +0x08
};

struct Callable_1410ECC10
{
	Captures16_1410ECC10 tCapture0;        // +0x00
	Callable_1410ECC10(const Callable_1410ECC10& tOther) : tCapture0(tOther.tCapture0) {}
	Callable_1410ECC10(HandlerTable_1410FCC70* pTable, unsigned int nId) { tCapture0.pTable = pTable; tCapture0.nId = nId; }
};

struct FunctionImpl_1410ECC10 : FunctionImplBase, Callable_1410ECC10
{
	FunctionImpl_1410ECC10(const Callable_1410ECC10& tCallable) : Callable_1410ECC10(static_cast<const Callable_1410ECC10&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x00000001410ECC30
	void GetTypeInfo() override;   // 0x000000014005F2E0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410ECC10
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410ECC10
	void* GetCallable() override;   // 0x000000014005F300
};

// non-original: the Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* EmptyFunctionImpl_141798A38::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_1410ECC10::Destroy(unsigned int nFlags);   // 0x000000014005F380
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

struct HandlerTable_1410FCC70
{
    unsigned int nNextId;                           // 0x00
    HashSet_1410FD660 tHandlers;                    // 0x08
    _RTL_CRITICAL_SECTION_1410FCC70 tLock;          // 0x28
};

struct Owner_1410FCC70
{
    unsigned char aUnknown00[0xf0];
    HandlerTable_1410FCC70 tTable;                  // 0xf0

    FunctionStorage* sub_00000001410FCC70(FunctionStorage* pOut, Slot_14008F8C0& tCallback);
};

// 0x00000001410FCC70
FunctionStorage* Owner_1410FCC70::sub_00000001410FCC70(FunctionStorage* pOut, Slot_14008F8C0& tCallback)
{
    HandlerTable_1410FCC70* pTable = &tTable;
    if (!tCallback.Get())
    {
        ::new (pOut) EmptyFunctionImpl_141798A38();
    }
    else
    {
        EnterCriticalSection(&pTable->tLock);
        unsigned int nId = pTable->nNextId++;
        {
            Entry_1410FD660 tEntry;
            tEntry.nKey = nId;
            tEntry.aPayload[0] = 1;
            sub_000000014008F8C0(tEntry.aPayload, &tCallback.nValue);
            pTable->tHandlers.sub_00000001410FD660(tEntry);
        }
        LeaveCriticalSection(&pTable->tLock);
        ::new (pOut) FunctionImpl_1410ECC10(Callable_1410ECC10(pTable, nId));
    }
    return pOut;
}
