// Clears the message: empties the string field when it is set and not the shared default and sets the flag back to true, drops the has-bits,
// then clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_1412C2450
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_1412C2450* pField);   // 0x0000000140A7D770

struct UnknownSet_1412C2450
{
    UnknownField_1412C2450* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

struct String_1412C2450
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern String_1412C2450* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void ClearUnknown_1412C2450(UnknownSet_1412C2450*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_00000001412C2450
{
    void* pVtbl;                         // 0x00
    UnknownSet_1412C2450* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    String_1412C2450* pName;             // 0x18
    bool b20;                            // 0x20
};

// 0x00000001412C2450
void sub_00000001412C2450(Message_00000001412C2450* pThis)
{
    if (pThis->aHasBits[0] & 3)
    {
        if ((pThis->aHasBits[0] & 1) && pThis->pName != g_0000000141DEAF58)
        {
            String_1412C2450* pName = pThis->pName;
            pName->pData[0] = 0;
            pName->nSize = 0;
        }
        pThis->b20 = true;
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_1412C2450(pThis->pUnknown);
}
