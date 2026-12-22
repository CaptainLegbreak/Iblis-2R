// iblis: std:c++17
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct _RTL_CRITICAL_SECTION_1410EB6D0 { unsigned char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION_1410EB6D0* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION_1410EB6D0* pSection);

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

unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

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
struct Entry_1410ECA30
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
    ~Entry_1410ECA30()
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
struct Iterator_1410ECA30
{
    UIntHashNode_14008B260* pNode;                  // 0x00
    UIntHashNode_14008B260** ppBucket;              // 0x08
    UIntHashNode_14008B260** ppEnd;                 // 0x10
};
struct InsertResult_1410ECA30
{
    Iterator_1410ECA30 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};
struct HashSet_1410ECA30 : UIntHashTable_14008B260
{
    InsertResult_1410ECA30 sub_00000001410ECA30(Entry_1410ECA30& tEntry);   // 0x00000001410ECA30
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

struct HandlerTable_14110B920;

struct Captures16_14110B920
{
	HandlerTable_14110B920* pTable;     // +0x00
	unsigned int nId;                   // +0x08
};

struct Callable_14110B920
{
	Captures16_14110B920 tCapture0;        // +0x00
	Callable_14110B920(const Callable_14110B920& tOther) : tCapture0(tOther.tCapture0) {}
	Callable_14110B920(HandlerTable_14110B920* pTable, unsigned int nId) { tCapture0.pTable = pTable; tCapture0.nId = nId; }
};

struct FunctionImpl_1410ECC10 : FunctionImplBase, Callable_14110B920
{
	FunctionImpl_1410ECC10(const Callable_14110B920& tCallable) : Callable_14110B920(static_cast<const Callable_14110B920&>(tCallable)) {}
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* AllocPayload_14008F8C0(size_t nSize)
{
    return sub_0000000140BB4BD0()->Allocate(nSize, 16);
}

struct Payload_14113D830
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
    template <class Impl>
    Payload_14113D830(Impl*, Payload_14113D830 tCallable) : nValue(1)
    {
        if (tCallable.Get())
        {
            void* pWhere = AllocPayload_14008F8C0(sizeof(Impl));
            if (pWhere != this)
                nValue = (unsigned long long)pWhere | 1;
            ::new (pWhere) Impl(static_cast<const Payload_14113D830&>(tCallable));
        }
    }
    ~Payload_14113D830()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct FunctionImpl_14110CBC0 : FunctionImplBase, Payload_14113D830
{
	FunctionImpl_14110CBC0(const Payload_14113D830& tOther) : Payload_14113D830(tOther) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000141110BA0
	void Invoke() override;   // 0x000000014110CCD0
	void GetTypeInfo() override;   // 0x000000014008E2D0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014110CBC0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014110CC00
	void* GetCallable() override;   // 0x000000014005F300
};

struct HandlerTable_14110B920
{
    unsigned int nNextId;                           // 0x00
    HashSet_1410ECA30 tHandlers;                    // 0x08
    _RTL_CRITICAL_SECTION_1410EB6D0 tLock;          // 0x28

    __forceinline void Add(FunctionStorage* pOut, const Payload_14113D830& tCallback)
    {
        if (!const_cast<Payload_14113D830&>(tCallback).Get())
        {
            ::new (pOut) EmptyFunctionImpl_141798A38();
        }
        else
        {
            EnterCriticalSection(&tLock);
            unsigned int nId = nNextId++;
            {
                Entry_1410ECA30 tEntry;
                tEntry.nKey = nId;
                sub_000000014006B8F0(tEntry.aPayload, &tCallback.nValue);
                tHandlers.sub_00000001410ECA30(tEntry);
            }
            LeaveCriticalSection(&tLock);
            ::new (pOut) FunctionImpl_1410ECC10(Callable_14110B920(this, nId));
        }
    }
};

struct Owner_14110B920
{
    unsigned char aUnknown00[0x2C0];
    HandlerTable_14110B920 tTable;                  // 0x2C0

    FunctionStorage* sub_000000014110B920(FunctionStorage* pOut, const Payload_14113D830& tCallback);
};


// Wraps the callback for the event it listens to, registers it under the next id and returns what removes it again.
// 0x000000014110B920
FunctionStorage* Owner_14110B920::sub_000000014110B920(FunctionStorage* pOut, const Payload_14113D830& tCallback)
{
    FunctionStorage*& pResult = pOut;
    HandlerTable_14110B920* pTable = &tTable;
    pTable->Add(pResult, Payload_14113D830((FunctionImpl_14110CBC0*)nullptr, Payload_14113D830(static_cast<const Payload_14113D830&>(tCallback))));
    return pResult;
}
