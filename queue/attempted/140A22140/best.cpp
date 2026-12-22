// A compiler-made scalar deleting destructor: releases the object's COM interfaces and closes its event handle,
// then runs the base destructor.
#include "D2R/Allocator.h"

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IUnknown_140A22140
{
    virtual long QueryInterface(const void* riid, void** ppv);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

template <class T>
inline void SafeRelease_140A22140(T*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}

struct Base_140A367D0
{
    Base_140A367D0();
    virtual ~Base_140A367D0();   // 0x0000000140A367D0
};

struct StopResult_140A367D0
{
    StopResult_140A367D0() {}
    void* p00;
};

struct Object_140A367D0;
StopResult_140A367D0* GetUnlocked(Object_140A367D0* pThis, StopResult_140A367D0* pResult);   // 0x0000000140A39500

struct Object_140A22140 : Base_140A367D0
{
    char unk08[0x28];
    IUnknown_140A22140* p30;                // 0x30
    char unk38[8];
    IUnknown_140A22140* p40;                // 0x40
    void* hEvent;                           // 0x48
    char unk50[0x68];
    IUnknown_140A22140* pB8;                // 0xB8

    Object_140A22140();
    ~Object_140A22140() override
    {
        if (p40)
        {
            StopResult_140A367D0 tResult;
            GetUnlocked((Object_140A367D0*)this, &tResult);
            SafeRelease_140A22140(p40);
        }
        if (hEvent)
        {
            CloseHandle(hEvent);
            hEvent = nullptr;
        }
        SafeRelease_140A22140(p30);
        SafeRelease_140A22140(pB8);
    }
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140A22140::Object_140A22140() {}

// 0x0000000140A22140 thunk vdtor:Object_140A22140
