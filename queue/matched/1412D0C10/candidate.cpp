// iblis: std:c++17
// Takes up to the asked number of bytes from the front of the connection's received data and moves the rest up; -1 without a
// connection or when it can't be read.
#include <cstring>
#include <algorithm>

struct State_141298CD0;
struct Handle_141298CD0
{
    State_141298CD0* pState;

    unsigned long long* Restart();   // 0x0000000141298CD0
};
// Received bytes.
struct Bytes_1412D0C10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    char* begin() { return pData; }
    // Takes out what is between the two; pFirst is the start of the data here.
    void erase(char* pFirst, char* pLast)
    {
        if (pFirst != pLast)
        {
            const long long nRest = nSize - (unsigned long long)pLast + (unsigned long long)pFirst;
            memmove(pFirst, pLast, nRest);
            nSize = pFirst + nRest - pData;
        }
    }
};
struct Stream_1412D0C10
{
    char a000[0xC0];
    Bytes_1412D0C10 tBytes;                 // 0x0C0
    char a0D0[0x09];
    bool bReadable;                         // 0x0D9
};
struct Owner_1412D0C10
{
    char a000[0x1E8];
    Stream_1412D0C10* pStream;              // 0x1E8
    char a1F0[0x38];
    Handle_141298CD0 tTimer;                // 0x228
};
struct Reader_1412D0C10
{
    void* p00;                              // 0x00
    Owner_1412D0C10* pOwner;                // 0x08

    int sub_00000001412D0C10(void* const& pTo, const unsigned long long& nSize);   // 0x00000001412D0C10
};

// 0x00000001412D0C10
int Reader_1412D0C10::sub_00000001412D0C10(void* const& pTo, const unsigned long long& nSize)
{
    Stream_1412D0C10* const pStream = pOwner->pStream;
    if (!pStream)
        return -1;
    const unsigned long long nAsked = nSize;
    int nResult;
    if (pStream->bReadable)
    {
        const unsigned long long n = std::min(nAsked, pStream->tBytes.nSize);
        memcpy(pTo, pStream->tBytes.pData, n);
        pStream->tBytes.erase(pStream->tBytes.begin(), pStream->tBytes.begin() + n);
        nResult = (int)n;
    }
    else
        nResult = -1;
    if (nResult > 0)
        pOwner->tTimer.Restart();
    return nResult;
}
