// Copy-constructs a range of 0xC0-byte entries (a payload and a flag byte) into uninitialized storage and returns
// the end of the copies.
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Payload_1402A5F00
{
    char data[0xB8];

    Payload_1402A5F00(const Payload_1402A5F00& other);   // 0x00000001402A5050
};

struct Entry_1408C48A0
{
    Payload_1402A5F00 tPayload;             // 0x00
    unsigned char bFlag;                    // 0xB8
    char unk0xB9[7];
};

// 0x00000001408C48A0
Entry_1408C48A0* sub_00000001408C48A0(void* pAllocator, const Entry_1408C48A0* pFirst, const Entry_1408C48A0* pLast, Entry_1408C48A0* pDest)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [=]() mutable -> Entry_1408C48A0*
    {
        (void)pAllocator;
        if (pFirst != pLast)
        {
            const long long nToSource = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<char*>(pDest);
            const long long nToDest = reinterpret_cast<char*>(pDest) - reinterpret_cast<const char*>(pFirst);
            do
            {
                new (&pDest->tPayload) Payload_1402A5F00(pFirst->tPayload);
                Entry_1408C48A0* pOut = reinterpret_cast<Entry_1408C48A0*>(const_cast<char*>(reinterpret_cast<const char*>(pFirst)) + nToDest);
                pOut->bFlag = reinterpret_cast<const Entry_1408C48A0*>(reinterpret_cast<char*>(pOut) + nToSource)->bFlag;
                ++pDest;
                ++pFirst;
            } while (pFirst != pLast);
        }
        return pDest;
    }();
}
