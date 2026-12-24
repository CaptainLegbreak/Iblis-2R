void Release(void* pHandle);   // 0x00000001405D3C30
// iblis: differs the handle is passed in rcx

struct Element_1405BB0F0
{
    char aUnk00[0xB0];
    void* pHandle;                  // 0xB0
    char aUnkB8[0x8];
};

struct Owner_1405BB0F0
{
    char aUnk00[0x38];
    Element_1405BB0F0* pBegin;      // 0x38
    Element_1405BB0F0* pEnd;        // 0x40
};

// Clears the owner's element vector: releases each element's handle, then empties it.
// 0x00000001405BB0F0
void sub_00000001405BB0F0(Owner_1405BB0F0* pOwner)
{
    Element_1405BB0F0* pLast = pOwner->pEnd;
    for (Element_1405BB0F0* pIt = pOwner->pBegin; pIt != pLast; ++pIt)
    {
        if (pIt->pHandle)
        {
            Release(pIt->pHandle);
        }
    }
    pOwner->pEnd = pOwner->pBegin;
}
