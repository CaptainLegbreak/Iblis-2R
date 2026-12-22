struct Owner_98D5A0;
void sub_000000014098D5A0(Owner_98D5A0* pData);   // 0x000000014098D5A0
void sub_000000014088B2B0(char* pSlot);   // 0x000000014088B2B0

struct Handle_14085F6A0
{
    void* pData;
    ~Handle_14085F6A0()
    {
        if (pData)
            sub_000000014098D5A0((Owner_98D5A0*)pData);
    }
};

struct Slot_14085F6A0
{
    void* pData;
};

struct Object_14085F6A0
{
    char pad0[0x20];
    Slot_14085F6A0 aFirst[5];               // 0x20
    Slot_14085F6A0 aSecond[5];              // 0x48
    Handle_14085F6A0 h70, h78, h80, h88, h90, h98; // 0x70

};

inline void DestroySlots(Slot_14085F6A0* pEnd)
{
    for (long long i = 5; i--;)
        sub_000000014088B2B0((char*)--pEnd);
}

// Destroys the object's six handles, then its two arrays of five slots, last to first.
// 0x000000014085F6A0
void sub_000000014085F6A0(Object_14085F6A0* pObject)
{
    pObject->h98.~Handle_14085F6A0();
    pObject->h90.~Handle_14085F6A0();
    pObject->h88.~Handle_14085F6A0();
    pObject->h80.~Handle_14085F6A0();
    pObject->h78.~Handle_14085F6A0();
    pObject->h70.~Handle_14085F6A0();
    DestroySlots(pObject->aSecond + 5);
    DestroySlots(pObject->aFirst + 5);
}
