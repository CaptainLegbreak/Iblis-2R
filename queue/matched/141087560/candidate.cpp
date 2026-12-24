// iblis: std:c++17
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct _RTL_CRITICAL_SECTION_141067400 { unsigned char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION_141067400* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION_141067400* pSection);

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

unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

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
struct Entry_141068750
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
    ~Entry_141068750()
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
struct Iterator_141068750
{
    UIntHashNode_14007C1C0* pNode;                  // 0x00
    UIntHashNode_14007C1C0** ppBucket;              // 0x08
    UIntHashNode_14007C1C0** ppEnd;                 // 0x10
};
struct InsertResult_141068750
{
    Iterator_141068750 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};
struct HashSet_141068750 : UIntHashTable_14007C1C0
{
    InsertResult_141068750 sub_0000000141068750(Entry_141068750& tEntry);   // 0x0000000141068750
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

struct HandlerTable_141087560;

struct Captures16_141087560
{
	HandlerTable_141087560* pTable;     // +0x00
	unsigned int nId;                   // +0x08
};

struct Callable_141087560
{
	Captures16_141087560 tCapture0;        // +0x00
	Callable_141087560(const Callable_141087560& tOther) : tCapture0(tOther.tCapture0) {}
	Callable_141087560(HandlerTable_141087560* pTable, unsigned int nId) { tCapture0.pTable = pTable; tCapture0.nId = nId; }
};

struct FunctionImpl_141068930 : FunctionImplBase, Callable_141087560
{
	FunctionImpl_141068930(const Callable_141087560& tCallable) : Callable_141087560(static_cast<const Callable_141087560&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000141068950
	void GetTypeInfo() override;   // 0x000000014005F0C0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141068930
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141068930
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* EmptyFunctionImpl_1416AB3C8::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_141068930::Destroy(unsigned int nFlags);   // 0x000000014005F160
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(size_t nSize)
{
    return sub_0000000140B3AC60()->Allocate(nSize, 16);
}

struct Payload_1410B91F0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
    template <class Impl>
    Payload_1410B91F0(Impl*, Payload_1410B91F0 tCallable) : nValue(1)
    {
        if (tCallable.Get())
        {
            void* pWhere = AllocPayload_14007FF80(sizeof(Impl));
            if (pWhere != this)
                nValue = (unsigned long long)pWhere | 1;
            ::new (pWhere) Impl(static_cast<const Payload_1410B91F0&>(tCallable));
        }
    }
    ~Payload_1410B91F0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct FunctionImpl_141088800 : FunctionImplBase, Payload_1410B91F0
{
	FunctionImpl_141088800(const Payload_1410B91F0& tOther) : Payload_1410B91F0(tOther) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014108C7C0
	void Invoke() override;   // 0x0000000141088910
	void GetTypeInfo() override;   // 0x000000014007E850
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141088800
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141088840
	void* GetCallable() override;   // 0x000000014005F0E0
};

struct HandlerTable_141087560
{
    unsigned int nNextId;                           // 0x00
    HashSet_141068750 tHandlers;                    // 0x08
    _RTL_CRITICAL_SECTION_141067400 tLock;          // 0x28

    __forceinline void Add(FunctionStorage* pOut, const Payload_1410B91F0& tCallback)
    {
        if (!const_cast<Payload_1410B91F0&>(tCallback).Get())
        {
            ::new (pOut) EmptyFunctionImpl_1416AB3C8();
        }
        else
        {
            EnterCriticalSection(&tLock);
            unsigned int nId = nNextId++;
            {
                Entry_141068750 tEntry;
                tEntry.nKey = nId;
                sub_00000001400660D0(tEntry.aPayload, &tCallback.nValue);
                tHandlers.sub_0000000141068750(tEntry);
            }
            LeaveCriticalSection(&tLock);
            ::new (pOut) FunctionImpl_141068930(Callable_141087560(this, nId));
        }
    }
};

struct Owner_141087560
{
    unsigned char aUnknown00[0x2C0];
    HandlerTable_141087560 tTable;                  // 0x2C0

    FunctionStorage* sub_0000000141087560(FunctionStorage* pOut, const Payload_1410B91F0& tCallback);
};


// Wraps the callback for the event it listens to, registers it under the next id and returns what removes it again.
// 0x0000000141087560
FunctionStorage* Owner_141087560::sub_0000000141087560(FunctionStorage* pOut, const Payload_1410B91F0& tCallback)
{
    FunctionStorage*& pResult = pOut;
    HandlerTable_141087560* pTable = &tTable;
    pTable->Add(pResult, Payload_1410B91F0((FunctionImpl_141088800*)nullptr, Payload_1410B91F0(static_cast<const Payload_1410B91F0&>(tCallback))));
    return pResult;
}
