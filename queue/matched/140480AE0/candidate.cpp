// Pushes a 16-byte string value from the arena, copying the characters (an empty string for null) with the
// writer's allocator, and returns true.

struct Stack_140480CB0
{
    void* pAllocator;                           // 0x00
    void* pOwnAllocator;                        // 0x08
    char* pStack;                               // 0x10
    char* pStackTop;                            // 0x18
    char* pStackEnd;                            // 0x20
};

struct Value_140480AE0
{
    unsigned long long aData[2];            // 0x00
};

struct StringRef_140480AE0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};

struct Writer_140480AE0
{
    char unk0x00[0x10];
    void* pAllocator;                       // 0x10
    char unk0x18[8];
    Stack_140480CB0 tStack;                 // 0x20
};

void sub_00000001404810C0(Stack_140480CB0* pStack);   // 0x00000001404810C0
struct Value_140084EC0 {
    static void SetStringRaw(Value_140480AE0* pValue, const StringRef_140480AE0* pRef, void* pAllocator); // 0x0000000140084EC0
};
// Value_140084EC0::SetStringRaw declaration moved to stub struct above

// 0x0000000140480AE0
bool sub_0000000140480AE0(Writer_140480AE0* pThis, const char* pText, unsigned int nLength)
{
    Stack_140480CB0* pStack = &pThis->tStack;
    if (pStack->pStackEnd - pStack->pStackTop < (long long)sizeof(Value_140480AE0))
        sub_00000001404810C0(pStack);
    Value_140480AE0* pNew = reinterpret_cast<Value_140480AE0*>(pStack->pStackTop);
    StringRef_140480AE0 tRef;
    tRef.nLength = nLength;
    pStack->pStackTop += sizeof(Value_140480AE0);
    void* pAllocator = pThis->pAllocator;
    *pNew = Value_140480AE0();
    tRef.pText = pText ? pText : "";
    Value_140084EC0::SetStringRaw(pNew, &tRef, pAllocator);
    return true;
}
