#include <string.h>

struct Allocator_140BCF100
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A string with a 23-character local buffer. Bit 0 of the first word marks the local form; the rest of that word
// is the allocator. Locally, the last buffer byte holds 23 minus the length; on the heap, the text pointer and the
// length follow the allocator.
struct String_140BCF100
{
    unsigned long long nTagged; // 0x00
    union
    {
        struct
        {
            char* pData;        // 0x08
            unsigned int nSize; // 0x10
        };
        struct
        {
            char aLocal[23];            // 0x08
            unsigned char nLocalRemain; // 0x1F
        };
    };

    bool IsLocal() const
    {
        return (nTagged & 1) != 0;
    }
    Allocator_140BCF100* GetAllocator() const
    {
        return (Allocator_140BCF100*)(nTagged & ~1ull);
    }

    void Assign(const char* pText, unsigned int nLength);
};

void sub_0000000140BCF2F0(String_140BCF100* pString, unsigned int nCapacity); // 0x0000000140BCF2F0

// Assigns nLength characters (the text may lie inside this string).
// 0x0000000140BCF100
void String_140BCF100::Assign(const char* pText, unsigned int nLength)
{ unsigned int k_nLength = nLength;
    if (k_nLength == 0)
    {
        if (IsLocal())
        {
            nTagged |= 1;
            aLocal[0] = 0;
            nLocalRemain = 23;
        }
        else
        {
            nTagged &= ~1ull;
            pData[0] = 0;
            nSize = 0;
        }
        return;
    }
    if (k_nLength <= 23)
    {
        if (IsLocal())
        {
            unsigned int& nCurrent = *(unsigned int*)&nLength; nCurrent = 23 - nLocalRemain;
            if (k_nLength < nCurrent)
                memmove(aLocal, pText, k_nLength);
            else
                memcpy(aLocal, pText, k_nLength);
        }
        else
        {
            GetAllocator()->Free(pData);
            memcpy(aLocal, pText, k_nLength);
        }
        nTagged |= 1;
        aLocal[k_nLength] = 0;
        nLocalRemain = (unsigned char)(23 - k_nLength);
    }
    else
    {
        sub_0000000140BCF2F0(this, k_nLength);
        memcpy(pData, pText, k_nLength);
        nTagged &= ~1ull;
        pData[k_nLength] = 0;
        nSize = k_nLength;
    }
}
