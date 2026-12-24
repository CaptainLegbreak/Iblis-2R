#include <string.h>
// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Callable_14143BD60
{
    virtual void Destroy(int nFlags);
};

void sub_000000014005F1C0(unsigned long long* pSlot);   // 0x000000014005F1C0
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Array_1401048D0;
void sub_000000014014C620(Array_1401048D0* pArray, unsigned long long nSize);   // 0x000000014014C620

// A callable slot: with bit 0 set it holds a heap pointer (tag cleared), otherwise the callable lives in the slot.
struct Slot_14143BD60
{
    unsigned long long aWords[5];

    void Reset()
    {
        Callable_14143BD60* pObject = (*(unsigned char*)aWords & 1) ? (Callable_14143BD60*)(aWords[0] & ~1ull) : (Callable_14143BD60*)aWords;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(aWords);
        }
    }
};

struct Source_14143BD60
{
    String_140088E90 tName;                 // 0x00
    unsigned long long nFirst;              // 0x28
    unsigned long long nSecond;             // 0x30
    unsigned long long aCallback[5];        // 0x38
};

struct Buffer_14143BD60
{
    char aArray[0x18];                      // 0x00
    unsigned long long nUsed;               // 0x18
    char pad20[0x08];
};

struct Session_14143BD60
{
    char pad00[0x18];
    String_140088E90 tName;                 // 0x18
    Slot_14143BD60 tCallback;               // 0x40
    Buffer_14143BD60 tFirst;                // 0x68
    Buffer_14143BD60 tSecond;               // 0x90

    void Restart();   // 0x000000014143C730
    bool Start(Source_14143BD60& tSource);
};

// Takes the source's name and callback, sizes both buffers, then restarts.
// 0x000000014143BD60
bool Session_14143BD60::Start(Source_14143BD60& tSource)
{
    tName.MoveFrom(tSource.tName);
    tCallback.Reset();
    sub_000000014008F8C0(tCallback.aWords, tSource.aCallback);
    sub_000000014014C620((Array_1401048D0*)tFirst.aArray, tSource.nFirst);
    tFirst.nUsed = 0;
    sub_000000014014C620((Array_1401048D0*)tSecond.aArray, tSource.nSecond);
    memset(&tSecond.nUsed, 0, sizeof(tSecond.nUsed));
    Restart();
    return true;
}
