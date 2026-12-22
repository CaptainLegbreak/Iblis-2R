void sub_00000001406435A0(void* pHandle);   // 0x00000001406435A0
// iblis: differs the handle is passed in rcx

struct Element_14062AA60
{
    char aUnk00[0xB0];
    void* pHandle;                  // 0xB0
    char aUnkB8[0x8];
};

struct Owner_14062AA60
{
    char aUnk00[0x38];
    Element_14062AA60* pBegin;      // 0x38
    Element_14062AA60* pEnd;        // 0x40
};

// Clears the owner's element vector: releases each element's handle, then empties it.
// 0x000000014062AA60
void sub_000000014062AA60(Owner_14062AA60* pOwner)
{
    Element_14062AA60* pLast = pOwner->pEnd;
    for (Element_14062AA60* pIt = pOwner->pBegin; pIt != pLast; ++pIt)
    {
        if (pIt->pHandle)
        {
            sub_00000001406435A0(pIt->pHandle);
        }
    }
    pOwner->pEnd = pOwner->pBegin;
}
