// Adds a callback to a locked id-keyed handler table and returns a blz::function that removes it again; an empty
// callback gives back an empty function.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct _RTL_CRITICAL_SECTION_1410787D0 { unsigned char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION_1410787D0* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION_1410787D0* pSection);

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Entry_1410791C0
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
    ~Entry_1410791C0()
    {
        Slot_14007FF80* pSlot = (Slot_14007FF80*)aPayload;
        IPayload_14007FF80* pObject = pSlot->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)pSlot);
        }
    }
};
struct Iterator_1410791C0
{
    UIntHashNode_14007C1C0* pNode;                  // 0x00
    UIntHashNode_14007C1C0** ppBucket;              // 0x08
    UIntHashNode_14007C1C0** ppEnd;                 // 0x10
};
struct InsertResult_1410791C0
{
    Iterator_1410791C0 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};
struct HashSet_1410791C0 : UIntHashTable_14007C1C0
{
    InsertResult_1410791C0 sub_00000001410791C0(const Entry_1410791C0& tEntry);   // 0x00000001410791C0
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

struct EmptyFunctionImpl_1416AB3C8 : FunctionImplBase
{
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000140063C80
	void GetTypeInfo() override;   // 0x0000000140066BF0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C69030
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C69030
	void* GetCallable() override;   // 0x000000014005F0E0
};

struct HandlerTable_1410787D0;

struct Captures16_1410793A0
{
	HandlerTable_1410787D0* pTable;     // +0x00
	unsigned int nId;                   // +0x08
};

struct Callable_1410793A0
{
	Captures16_1410793A0 tCapture0;        // +0x00
	Callable_1410793A0(const Callable_1410793A0& tOther) : tCapture0(tOther.tCapture0) {}
	Callable_1410793A0(HandlerTable_1410787D0* pTable, unsigned int nId) { tCapture0.pTable = pTable; tCapture0.nId = nId; }
};

struct FunctionImpl_1410793A0 : FunctionImplBase, Callable_1410793A0
{
	FunctionImpl_1410793A0(const Callable_1410793A0& tCallable) : Callable_1410793A0(static_cast<const Callable_1410793A0&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000141068950
	void GetTypeInfo() override;   // 0x000000014005F0C0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410793A0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410793A0
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* EmptyFunctionImpl_1416AB3C8::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_1410793A0::Destroy(unsigned int nFlags);   // 0x000000014005F160
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

struct HandlerTable_1410787D0
{
    unsigned int nNextId;                           // 0x00
    HashSet_1410791C0 tHandlers;                    // 0x08
    _RTL_CRITICAL_SECTION_1410787D0 tLock;          // 0x28
};

struct Owner_1410787D0
{
    unsigned char aUnknown00[0xf0];
    HandlerTable_1410787D0 tTable;                  // 0xf0

    FunctionStorage* sub_00000001410787D0(FunctionStorage* pOut, Slot_14007FF80& tCallback);
};

// 0x00000001410787D0
FunctionStorage* Owner_1410787D0::sub_00000001410787D0(FunctionStorage* pOut, Slot_14007FF80& tCallback)
{
    HandlerTable_1410787D0* pTable = &tTable;
    if (!tCallback.Get())
    {
        ::new (pOut) EmptyFunctionImpl_1416AB3C8();
    }
    else
    {
        EnterCriticalSection(&pTable->tLock);
        unsigned int nId = pTable->nNextId++;
        {
            Entry_1410791C0 tEntry;
            tEntry.nKey = nId;
            tEntry.aPayload[0] = 1;
            sub_000000014007FF80(tEntry.aPayload, &tCallback.nValue);
            pTable->tHandlers.sub_00000001410791C0(tEntry);
        }
        LeaveCriticalSection(&pTable->tLock);
        ::new (pOut) FunctionImpl_1410793A0(Callable_1410793A0(pTable, nId));
    }
    return pOut;
}
