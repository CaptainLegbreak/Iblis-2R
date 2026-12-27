#include <string.h>
// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Callable_1413ACED0
{
    virtual void Destroy(int nFlags);
};

void sub_000000014005EF70(unsigned long long* pSlot);   // 0x000000014005EF70
// iblis: differs the same objects under the type names this unit uses
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs the same objects under the type names this unit uses

struct Array_1400E8220;
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390

// A callable slot: with bit 0 set it holds a heap pointer (tag cleared), otherwise the callable lives in the slot.
struct Slot_1413ACED0
{
    unsigned long long aWords[5];

    void Reset()
    {
        Callable_1413ACED0* pObject = (*(unsigned char*)aWords & 1) ? (Callable_1413ACED0*)(aWords[0] & ~1ull) : (Callable_1413ACED0*)aWords;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(aWords);
        }
    }
};

struct Source_1413ACED0
{
    String_14007A040 tName;                 // 0x00
    unsigned long long nFirst;              // 0x28
    unsigned long long nSecond;             // 0x30
    unsigned long long aCallback[5];        // 0x38
};

struct Buffer_1413ACED0
{
    char aArray[0x18];                      // 0x00
    unsigned long long nUsed;               // 0x18
    char pad20[8]; void SetSize(unsigned long long n) { sub_0000000140121390((Array_1400E8220*)aArray, n); nUsed = 0; }
};

struct Session_1413ACED0
{
    char pad00[0x18];
    String_14007A040 tName;                 // 0x18
    Slot_1413ACED0 tCallback;               // 0x40
    Buffer_1413ACED0 tFirst;                // 0x68
    Buffer_1413ACED0 tSecond;               // 0x90

    void Restart();   // 0x00000001413AD8A0
    bool Start(Source_1413ACED0& tSource);
};

// Takes the source's name and callback, sizes both buffers, then restarts.
// 0x00000001413ACED0
bool Session_1413ACED0::Start(Source_1413ACED0& tSource)
{
    tName.MoveFrom(tSource.tName);
    tCallback.Reset();
    sub_000000014007FF80(tCallback.aWords, tSource.aCallback);
    tFirst.SetSize(tSource.nFirst); tSecond.SetSize(tSource.nSecond);
    Restart();
    return true;
}
