struct String_140F58EB0
{
    char pad0[0x10];
    int nCapacity;           // 0x10
    char pad14[0x20 - 0x14];
    union
    {
        char szInline[8];    // 0x20
        char* pHeap;         // 0x20
    };
};

struct Target_140F58EB0 { void Assign(const char* szText, unsigned long long nLength = 0); // 0x00000001407E6720
    };

struct Object_140F58EB0
{
    char pad0[0x14];
    unsigned short wFlags;   // 0x14
    char pad16[0x50 - 0x16];
    String_140F58EB0* pName; // 0x50
    char pad58[0x108 - 0x58];
    Target_140F58EB0 tTarget; // 0x108
};

// 0x0000000140F58EB0
bool sub_0000000140F58EB0(Object_140F58EB0* pObject)
{
    pObject->wFlags &= ~8;
    String_140F58EB0* pName = pObject->pName;
    pObject->tTarget.Assign(pName ? (pName->nCapacity >= 0 ? pName->szInline : pName->pHeap) : nullptr);
    return true;
}
