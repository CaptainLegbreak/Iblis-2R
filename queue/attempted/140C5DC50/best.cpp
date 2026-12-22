// iblis: std:c++17
extern const char g_00000001417D3290[];   // 0x00000001417D3290
struct ProtoString_1413B9650
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x10];                 // 0x18
};
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

__forceinline char ToLower(int c)
{
    return c >= 'A' && c - 'A' <= 'Z' - 'A' ? static_cast<char>(c + 32) : static_cast<char>(c);
}

// The case-insensitive compare, kept here so the compiler sees that it writes no memory, as the original's
// whole-program build did.
static __declspec(noinline) int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond);
// 0x0000000140BC5FB0
static int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond)
{
    int nFirst;
    int nSecond;
    do
    {
        nFirst = static_cast<unsigned char>(ToLower(*szFirst));
        szFirst++;
        nSecond = static_cast<unsigned char>(ToLower(*szSecond));
        szSecond++;
    } while (nFirst && nFirst == nSecond);
    return nFirst - nSecond;
}

// The value part of an entry: a oneof whose case 2 is an integer.
struct Value_140C5DC50
{
    char pad00[0x18];
    long long nInteger;                 // 0x18
    int nCase;                          // 0x20

    long long GetInteger() const { return nCase == 2 ? nInteger : 0; }
};

struct UnknownFieldSet_140C31730
{
    void* pFields;
    UnknownFieldSet_140C31730() : pFields(nullptr) {}
};

// A named entry (protobuf 2.x message, 0x28 bytes): name and value.
struct Message
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_140C31730 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* pText;              // 0x18
    Value_140C5DC50* pChild;                   // 0x20

    Message(const Message& from)
        : pVtbl(g_00000001417D3290)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        pText = pEmpty;
        pChild = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Message& from);   // 0x00000001411C8380
    const Value_140C5DC50& value() const;
};
extern Message* g_0000000141E0FB88;   // 0x0000000141E0FB88
void sub_00000001411C7CC0(Message* pThis);   // 0x00000001411C7CC0

inline const Value_140C5DC50& Message::value() const
{
    return pChild != nullptr ? *pChild : *g_0000000141E0FB88->pChild;
}

struct RepeatedPtrField_140C5DC50
{
    Message** ppElements;               // 0x00
    int nSize;                          // 0x08

    Message** begin() const { return ppElements; }
    Message** end() const { return ppElements + nSize; }
};

// Looks up an entry by name (case-insensitive) that has an integer value; gives the value and true when found.
// 0x0000000140C5DC50
bool sub_0000000140C5DC50(const RepeatedPtrField_140C5DC50* pEntries, const char* szName, int* pValue)
{
    for (Message** ppEntry = pEntries->begin(); ppEntry != pEntries->end(); ++ppEntry)
    {
        Message tEntry(**ppEntry);
        if ((tEntry.aHasBits[0] & 3) == 3 && tEntry.value().nCase == 2 && sub_0000000140BC5FB0(tEntry.pText->pData, szName) == 0)
        {
            *pValue = (int)tEntry.value().GetInteger();
            sub_00000001411C7CC0(&tEntry);
            return true;
        }
        sub_00000001411C7CC0(&tEntry);
    }
    return false;
}
