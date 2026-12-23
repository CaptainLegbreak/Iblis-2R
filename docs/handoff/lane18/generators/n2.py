from atom import w,W
v='1410F13F0'
N=open('/home/claude/iblis-2r/queue/matched/1411060E0/candidate.cpp').read()
N=N[:N.index('struct Owner_1411060E0')]
def mk(v,dt,rest,loop):
    return N.replace('1411060E0',v)+f'''struct IAllocator_415AEB00
{{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
}};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct CRITICAL_SECTION
{{
    char aData[0x28];
}};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Lock_{v}
{{
    CRITICAL_SECTION* pSection;

    __forceinline Lock_{v}(CRITICAL_SECTION& tSection) : pSection(&tSection) {{ EnterCriticalSection(pSection); }}
    __forceinline ~Lock_{v}() {{ LeaveCriticalSection(pSection); }}
}};

extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
{dt}
template <class Node>
struct Map_{v}
{{
    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline void Clear()
    {{
        if (ppBuckets)
        {{
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {{
{loop}                ppBuckets[i] = nullptr;
            }}
        }}
        nSize = 0;
    }}
}};
{rest}'''
LP='''                Node* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node* pNext = pNode->pNext;
                    pNode->~Node();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
'''
MSG=lambda v,n,vt:f'''
struct MessageBase{n}_{v}
{{
    const void* pVtbl;                      // 0x00
    ~MessageBase{n}_{v}() {{ pVtbl = g_000000014176C5F0; }}
}};
extern void* g_0000000{vt}[];   // 0x0000000{vt}
struct Metadata{n}_{v}
{{
    char aData[0x10];
    ~Metadata{n}_{v}() {{ sub_0000000140A7CCF0(this); }}
}};
struct Message{n}_{v} : MessageBase{n}_{v}
{{
    Metadata{n}_{v} tMetadata;             // 0x08
    char aUnknown18[0x28 - 0x18];
    ~Message{n}_{v}() {{ pVtbl = g_0000000{vt}; }}
}};
'''
FUN=lambda v:f'''
struct FunctionImplBase
{{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
}};
union Tagged14005F1C0
{{
    unsigned char bHeap : 1;
    unsigned long long nValue;
}};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// blz::function: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Function_{v}
{{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get() {{ return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this; }}
    __forceinline void Reset()
    {{
        FunctionImplBase* pObject = Get();
        if (pObject)
        {{
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }}
    }}
    __forceinline ~Function_{v}() {{ Reset(); }}
}};
'''
def f1(v):
    dt=MSG(v,1,'1417D2E00')+FUN(v)+f'''
// Two messages, the key and the value.
struct PairNode_{v}
{{
    PairNode_{v}* pNext;              // 0x00
    Message1_{v} tKey;                // 0x08
    Message1_{v} tValue;              // 0x30
}};
struct CallbackNode_{v}
{{
    CallbackNode_{v}* pNext;          // 0x00
    unsigned long long nKey;                // 0x08
    Function_{v} tCallback;           // 0x10
}};
'''
    rest=f'''
struct SRWLOCK
{{
    void* p;
}};
struct CONDITION_VARIABLE
{{
    void* p;
}};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK* pLock);
extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableSRW(CONDITION_VARIABLE* pCondition, SRWLOCK* pLock, unsigned long nMilliseconds, unsigned long nFlags);
extern "C" __declspec(dllimport) void __stdcall WakeAllConditionVariable(CONDITION_VARIABLE* pCondition);

// A lock for one writer or several readers: the state's top bit stands for the writer, the rest counts the readers.
struct SharedLock_{v}
{{
    SRWLOCK tMutex;                         // 0x00
    CONDITION_VARIABLE tEntry;              // 0x08
    CONDITION_VARIABLE tReaders;            // 0x10
    unsigned int nState;                    // 0x18

    __forceinline void Lock()
    {{
        AcquireSRWLockExclusive(&tMutex);
        while (nState & 0x80000000)
            SleepConditionVariableSRW(&tEntry, &tMutex, 0xFFFFFFFF, 0);
        nState |= 0x80000000;
        while (nState & 0x7FFFFFFF)
            SleepConditionVariableSRW(&tReaders, &tMutex, 0xFFFFFFFF, 0);
        ReleaseSRWLockExclusive(&tMutex);
    }}
    __forceinline void Unlock()
    {{
        AcquireSRWLockExclusive(&tMutex);
        nState = 0;
        WakeAllConditionVariable(&tEntry);
        ReleaseSRWLockExclusive(&tMutex);
    }}
}};

struct Listener_{v}
{{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();                   // 0x18
}};
void sub_0000000141137B60(void* pObject);   // 0x0000000141137B60
void sub_0000000141135EF0(void* pObject);   // 0x0000000141135EF0
void sub_00000001411362C0(void* pMember);   // 0x00000001411362C0
struct Object_1410F3F00
{{
    unsigned char pad00[0x20];
    unsigned char tMember[8];               // 0x20
}};

struct Owner_{v}
{{
    char aUnknown00[0x28];
    Map_{v}<PairNode_{v}> tPairs;           // 0x28
    char aUnknown40[0x48 - 0x40];
    SharedLock_{v} tPairsLock;        // 0x48
    Object_1410F3F00* pObject;              // 0x68
    CRITICAL_SECTION tObjectLock;           // 0x70
    void* pStore;                           // 0x98
    Listener_{v} tListener;           // 0xA0
    char aUnknownA8[0xE0 - 0xA8];
    Map_{v}<CallbackNode_{v}> tFirst;       // 0xE0
    char aUnknownF8[0x100 - 0xF8];
    CRITICAL_SECTION tFirstLock;            // 0x100
    char aUnknown128[0x130 - 0x128];
    Map_{v}<CallbackNode_{v}> tSecond;      // 0x130
    char aUnknown148[0x150 - 0x148];
    CRITICAL_SECTION tSecondLock;           // 0x150

    void sub_0000000{v}(int nChannel);
}};

// Takes back the two presence callbacks from the channel with this id and empties everything that was kept for them.
// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(int nChannel)
{{
    Notify_{v}(nChannel, 0x890AB85F80000001ull);
    Notify_{v}(nChannel, 0x890AB85F80000002ull);
    tListener.Clear();
    sub_0000000141137B60(pStore);
    tPairsLock.Lock();
    tPairs.Clear();
    tPairsLock.Unlock();
    {{
        Lock_{v} tLock(tObjectLock);
        Object_1410F3F00* pKept = pObject;
        sub_0000000141135EF0(pKept);
        sub_00000001411362C0(pKept->tMember);
    }}
    {{
        Lock_{v} tLock(tSecondLock);
        tSecond.Clear();
    }}
    {{
        Lock_{v} tLock(tFirstLock);
        tFirst.Clear();
    }}
}}
'''
    return mk(v,dt,rest,LP)
w(v,'a0',f1(v))
def f2(v):
    st=f'''
struct String_{v}
{{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    ~String_{v}()
    {{
        if (nCapacity >= 0)
        {{
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }}
    }}
}};
'''
    dt=MSG(v,1,'1417CBD98').replace('    char aUnknown18[0x28 - 0x18];\n','    char aUnknown18[0x20 - 0x18];\n')+MSG(v,2,'1417CBF80')+FUN(v)+st+f'''
void sub_0000000141135440(void* pObject);   // 0x0000000141135440
struct Value_{v}
{{
    char aData[8];
    ~Value_{v}() {{ sub_0000000141135440(this); }}
}};
struct FirstNode_{v}
{{
    FirstNode_{v}* pNext;             // 0x00
    Message1_{v} tKey;                // 0x08
    Value_{v} tValue;                 // 0x28
}};
struct SecondNode_{v}
{{
    SecondNode_{v}* pNext;            // 0x00
    String_{v} tName;                 // 0x08
    Message1_{v} tKey;                // 0x30
    Message2_{v} tValue;              // 0x50
}};
'''
    rest=f'''
struct Tables_{v}
{{
    Map_{v}<FirstNode_{v}> tFirst;          // 0x00
    char aUnknown18[0x20 - 0x18];
    Map_{v}<SecondNode_{v}> tSecond;        // 0x20
}};

struct Owner_{v}
{{
    char aUnknown00[0x28];
    Tables_{v}* pTables;              // 0x28
    CRITICAL_SECTION tLock;                 // 0x30
    char aUnknown58[0xF8 - 0x58];
    Function_{v} tOnFirst;            // 0xF8
    Function_{v} tOnSecond;           // 0x120

    void sub_0000000{v}(int nChannel);
}};

// Takes back the two session callbacks from the channel with this id, empties both tables and drops the two callbacks.
// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(int nChannel)
{{
    Notify_{v}(nChannel, 0x7FE36B3280000001ull);
    Notify_{v}(nChannel, 0x7FE36B3280000002ull);
    {{
        Lock_{v} tGuard(tLock);
        Tables_{v}* pKept = pTables;
        pKept->tFirst.Clear();
        pKept->tSecond.Clear();
    }}
    tOnFirst.Reset();
    tOnSecond.Reset();
}}
'''
    return mk(v,dt,rest,LP)
w('1410EBC90','a0',f2('1410EBC90'))
s=open(W+'1410F13F0/a0.cpp').read(); v='1410F13F0'
O='''        Object_1410F3F00* pKept = pObject;
        sub_0000000141135EF0(pKept);
        sub_00000001411362C0(pKept->tMember);
'''
assert O in s
ob='''    unsigned char tMember[8];               // 0x20
};'''
s1=s.replace(ob,ob[:-2]+'''
    __forceinline void Clear()
    {
        sub_0000000141135EF0(this);
        sub_00000001411362C0(tMember);
    }
};''')
w(v,'b0',s1.replace(O,'        pObject->Clear();\n'))
w(v,'b1',s.replace(O,O.replace('Object_1410F3F00* pKept','Object_1410F3F00& tKept').replace('= pObject','= *pObject').replace('(pKept)','(&tKept)').replace('pKept->','tKept.')))
w(v,'b2',s1.replace(O,'        Object_1410F3F00* const pKept = pObject;\n        pKept->Clear();\n'))
L=f'    __forceinline Lock_{v}(CRITICAL_SECTION& tSection) : pSection(&tSection) {{ EnterCriticalSection(pSection); }}'
assert L in s
alt=s.replace(f'    CRITICAL_SECTION* pSection;\n\n    __forceinline Lock_{v}(CRITICAL_SECTION& tSection) : pSection(&tSection) {{ EnterCriticalSection(pSection); }}\n    __forceinline ~Lock_{v}() {{ LeaveCriticalSection(pSection); }}',f'    CRITICAL_SECTION& tSection;\n\n    __forceinline Lock_{v}(CRITICAL_SECTION& t) : tSection(t) {{ EnterCriticalSection(&tSection); }}\n    __forceinline ~Lock_{v}() {{ LeaveCriticalSection(&tSection); }}')
w(v,'b3',alt)
w(v,'b4',s.replace(O,O.replace('sub_00000001411362C0(pKept->tMember);','sub_00000001411362C0((char*)pKept + 0x20);')))
s=open(W+'1410EBC90/a0.cpp').read(); v='1410EBC90'
K='''        Tables_%s* pKept = pTables;
        pKept->tFirst.Clear();
        pKept->tSecond.Clear();
'''%v
assert K in s
w(v,'b0',s.replace(K,'        pTables->Clear();\n').replace(f'// 0x20\n}};\n\nstruct Owner_','// 0x20\n\n    __forceinline void Clear()\n    {\n        tFirst.Clear();\n        tSecond.Clear();\n    }\n};\n\nstruct Owner_'))
w(v,'b1',s.replace(K,'        pTables->tFirst.Clear();\n        pTables->tSecond.Clear();\n'))
b=open(W+v+'/b0.cpp').read()
w(v,'b2',b.replace('tOnFirst.Reset();','tOnFirst = nullptr;').replace('tOnSecond.Reset();','tOnSecond = nullptr;').replace(f'    __forceinline ~Function_{v}()',f'    __forceinline void operator=(decltype(nullptr)) {{ Reset(); }}\n    __forceinline ~Function_{v}()'))
w(v,'b3',b.replace(f'    {{\n        Lock_{v} tGuard(tLock);\n        pTables->Clear();\n    }}\n','    ClearTables();\n').replace(f'    void sub_0000000{v}(int nChannel);\n}};',f'    __forceinline void ClearTables()\n    {{\n        Lock_{v} tGuard(tLock);\n        pTables->Clear();\n    }}\n    void sub_0000000{v}(int nChannel);\n}};'))
