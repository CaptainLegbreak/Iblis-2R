#include <string.h>

struct Obj_1412CCEB0;
long long sub_00000001412CCEB0(Obj_1412CCEB0* p);   // 0x00000001412CCEB0

// std::basic_streambuf<char>, as far as xsgetn reads it.
struct StreamBuf_1412CC180
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual int Uflow();
    char pad08[0x30];
    char** ppGetNext;                       // 0x38
    char pad40[0x10];
    int* pGetCount;                         // 0x50

    void Gbump(int nOffset)
    {
        *pGetCount -= nOffset;
        *ppGetNext += nOffset;
    }
};

// std::basic_streambuf<char>::xsgetn: copies what the buffer holds, refilling it a character at a time through uflow.
// 0x00000001412CC180
long long sub_00000001412CC180(StreamBuf_1412CC180* pThis, char* pOut, long long nCount)
{
    const long long nStart = nCount;
    while (0 < nCount)
    {
        long long nSize = sub_00000001412CCEB0((Obj_1412CCEB0*)pThis);
        if (0 < nSize)
        {
            nSize = nCount >= nSize ? nSize : nCount;
            memcpy(pOut, *pThis->ppGetNext, (unsigned long long)nSize);
            pOut += nSize;
            nCount -= nSize;
            pThis->Gbump((int)nSize);
        }
        else
        {
            const int nMeta = pThis->Uflow();
            if (nMeta == -1)
                break;
            *pOut++ = (char)nMeta;
            --nCount;
        }
    }
    return nStart - nCount;
}
