extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Buffer_0000000140F0C530;
bool sub_0000000140F0C530(Buffer_0000000140F0C530* pBuffer, unsigned int nCapacity);  // 0x0000000140F0C530
bool sub_0000000140F0AB80(void* pItem, unsigned int n);   // 0x0000000140F0AB80

struct Buffer_0000000140F0C530
{
    unsigned char* pData;                   // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetSize(unsigned int n)
    {
        if (n > nSize)
        {
            if (nCapacity == 0)
            {
                if (!sub_0000000140F0C530(this, n))
                    return false;
            }
            else if (n > nCapacity)
            {
                unsigned int nNew;
                if (n == 0)
                {
                    nNew = 8;
                }
                else
                {
                    nNew = n + 8 + (n >> 1);
                    if (nNew < n)
                        return false;
                }
                if (!sub_0000000140F0C530(this, nNew))
                    return false;
            }
        }
        nSize = n;
        return true;
    }
};

struct Owner_140F0B2D0
{
    char pad00[8];
    void** ppItems;                         // 0x08
    char pad10[0x18 - 0x10];
    unsigned int nIndex;                    // 0x18
    char pad1C[0x28 - 0x1C];
    unsigned int nCount;                    // 0x28
    char pad2C[0x30 - 0x2C];
    Buffer_0000000140F0C530 tFirst;         // 0x30
    Buffer_0000000140F0C530 tSecond;        // 0x40

    bool Resize(unsigned int n);
    void* Current() const { return ppItems[nIndex]; }
};

// 0x0000000140F0B2D0
bool Owner_140F0B2D0::Resize(unsigned int n)
{
    if (!sub_0000000140F0AB80(Current(), n))
        return false;
    if (!tFirst.SetSize(n))
        return false;
    if (!tSecond.SetSize(n))
        return false;
    if (nCount < n)
    {
        unsigned int nAdded = n - nCount;
        memset(tFirst.pData + nCount, 0, nAdded);
        memset(tSecond.pData + nCount, 0, nAdded);
    }
    nCount = n;
    return true;
}

