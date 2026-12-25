// A compiler-made scalar deleting destructor: the class over its polymorphic base, a constructor the compiler emits its
// vtable from, and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14006E660
{
    Object_14006E660() {}
    virtual ~Object_14006E660() {}          // 0x000000014006E660 is its deleting destructor
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4();   // 0x000000014005F110
    virtual void Slot5();   // 0x00000001400787C0
    virtual void Slot6();   // 0x0000000140066F60
    virtual void Slot7();   // 0x00000001400787A0
};
struct Object_1400786B0 : Object_14006E660
{
    Object_1400786B0();
    ~Object_1400786B0() override {}
    void Slot1() override;   // 0x0000000140078600
    void Slot2() override;   // 0x00000001400785F0
    void Slot3() override;   // 0x00000001400785D0
    void Slot5() override;   // 0x0000000140078870
    void Slot6() override;   // 0x0000000140066BF0
    void Slot7() override;   // 0x0000000140078860
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1400786B0::Object_1400786B0() {}

// 0x00000001400786B0 thunk vdtor:Object_1400786B0
