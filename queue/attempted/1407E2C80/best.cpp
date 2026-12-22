#include "D2R/Allocator.h"

struct Object_1407D94F0;
Object_1407D94F0* sub_00000001407D94F0(Object_1407D94F0* pObject);   // 0x00000001407D94F0
struct Buffer_1407E29A0;
Buffer_1407E29A0* sub_00000001407E29A0(Buffer_1407E29A0* pBuffer);   // 0x00000001407E29A0

struct Holder_1407E2C80
{
    Object_1407D94F0* p;
    __forceinline void Reset(Object_1407D94F0* pNew) { if (p) sub_00000001407D94F0(p); p = pNew; }
    __forceinline ~Holder_1407E2C80() { Object_1407D94F0* pOld = p; if (pOld) sub_00000001407D94F0(pOld); p = nullptr; }
};
struct Data_1407E2C80
{
    char unk0x00[0x68];
    Holder_1407E2C80 tHolder;              // 0x68
    char unk0x70[0x10];

};

struct Object_1407DDDF0
{
    char unk0x008[0xF0];

    virtual ~Object_1407DDDF0();            // 0x00000001407DDDF0
};
struct Object_1407E2C80 : Object_1407DDDF0
{
    Data_1407E2C80* pData;                  // 0x0F8
    Buffer_1407E29A0* pBuffer;              // 0x100

    Object_1407E2C80();
    ~Object_1407E2C80() override
    {
        if (pData)
        {
            pData->~Data_1407E2C80();
            operator delete(pData, sizeof(Data_1407E2C80));
        }
        if (pBuffer)
            sub_00000001407E29A0(pBuffer);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1407E2C80::Object_1407E2C80() {}

// 0x00000001407E2C80 thunk vdtor:Object_1407E2C80
