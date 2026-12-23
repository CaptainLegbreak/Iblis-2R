// Pushes a 16-byte string value from the arena, copying the characters (an empty string for null) with the
// writer's allocator, and returns true.
extern char g_0000000141717B68[];   // 0x0000000141717B68

struct Stack_1404CD0E0
{
    void* pAllocator;                           // 0x00
    void* pOwnAllocator;                        // 0x08
    char* pStack;                               // 0x10
    char* pStackTop;                            // 0x18
    char* pStackEnd;                            // 0x20
};

struct Value_1404CCF10
{
    unsigned long long aData[2];            // 0x00
};

struct StringRef_1404CCF10
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};

struct Writer_1404CCF10
{
    char unk0x00[0x10];
    void* pAllocator;                       // 0x10
    char unk0x18[8];
    Stack_1404CD0E0 tStack;                 // 0x20
};

void sub_00000001404CD4F0(Stack_1404CD0E0* pStack);   // 0x00000001404CD4F0
struct Value_14006BEB0 {
    static void SetStringRaw(Value_1404CCF10* pValue, const StringRef_1404CCF10* pRef, void* pAllocator); // 0x000000014006BEB0
};
// Value_14006BEB0::SetStringRaw declaration moved to stub struct above

// 0x00000001404CCF10
bool sub_00000001404CCF10(Writer_1404CCF10* pThis, const char* pText, unsigned int nLength)
{
    Stack_1404CD0E0* pStack = &pThis->tStack;
    if (pStack->pStackEnd - pStack->pStackTop < (long long)sizeof(Value_1404CCF10))
        sub_00000001404CD4F0(pStack);
    Value_1404CCF10* pNew = reinterpret_cast<Value_1404CCF10*>(pStack->pStackTop);
    StringRef_1404CCF10 tRef;
    tRef.nLength = nLength;
    pStack->pStackTop += sizeof(Value_1404CCF10);
    void* pAllocator = pThis->pAllocator;
    *pNew = Value_1404CCF10();
    tRef.pText = pText ? pText : g_0000000141717B68;
    Value_14006BEB0::SetStringRaw(pNew, &tRef, pAllocator);
    return true;
}
