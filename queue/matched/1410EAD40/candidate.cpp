// Builds the object from a descriptor: the base part stores its vtable and copies the descriptor's header and payload,
// then the derived part copies the trailing count and value and installs its own vtable.

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD4D0[];   // 0x00000001417BD4D0

void String_000000014005D060(void* pTo, const void* pFrom); // 0x000000014005D060

struct Header_00000001410EAD40
{
    unsigned long long nId;                 // 0x00
    unsigned short nKind;                   // 0x08
    unsigned char nFlags;                   // 0x0A
};

struct Desc_00000001410EAD40
{
    Header_00000001410EAD40 tHeader;        // 0x00
    unsigned long long aPayload[5];         // 0x10
    int nCount;                             // 0x38
    unsigned long long nValue;              // 0x40
};

struct Object_00000001410EAD40
{
    const void* volatile pVtbl;             // 0x00
    Header_00000001410EAD40 tHeader;        // 0x08
    unsigned long long aPayload[5];         // 0x18
    int nCount;                             // 0x40
    unsigned long long nValue;              // 0x48
};

// 0x00000001410EAD40
Object_00000001410EAD40* sub_00000001410EAD40(Object_00000001410EAD40* pThis, const Desc_00000001410EAD40* pDesc)
{
    pThis->pVtbl = g_0000000141717548;
    pThis->tHeader.nId = pDesc->tHeader.nId;
    pThis->tHeader.nKind = pDesc->tHeader.nKind;
    pThis->tHeader.nFlags = pDesc->tHeader.nFlags;
    String_000000014005D060(pThis->aPayload, pDesc->aPayload);
    pThis->nCount = pDesc->nCount;
    pThis->nValue = pDesc->nValue;
    pThis->pVtbl = g_00000001417BD4D0;
    return pThis;
}
