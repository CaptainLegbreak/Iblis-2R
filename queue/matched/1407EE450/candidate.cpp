struct Owner_98D5A0;
void sub_000000014091A9E0(Owner_98D5A0* pData);   // 0x000000014091A9E0
void sub_0000000140819EB0(char* pSlot);   // 0x0000000140819EB0

struct Handle_1407EE450
{
    void* pData;
    ~Handle_1407EE450()
    {
        if (pData)
            sub_000000014091A9E0((Owner_98D5A0*)pData);
    }
};

struct Slot_1407EE450
{
    void* pData;
};

struct Object_1407EE450
{
    char pad0[0x20];
    Slot_1407EE450 aFirst[5];               // 0x20
    Slot_1407EE450 aSecond[5];              // 0x48
    Handle_1407EE450 h70, h78, h80, h88, h90, h98; // 0x70

};

inline void DestroySlots(Slot_1407EE450* pEnd)
{
    for (long long i = 5; i--;)
        sub_0000000140819EB0((char*)--pEnd);
}

// Destroys the object's six handles, then its two arrays of five slots, last to first.
// 0x00000001407EE450
void sub_00000001407EE450(Object_1407EE450* pObject)
{
    pObject->h98.~Handle_1407EE450();
    pObject->h90.~Handle_1407EE450();
    pObject->h88.~Handle_1407EE450();
    pObject->h80.~Handle_1407EE450();
    pObject->h78.~Handle_1407EE450();
    pObject->h70.~Handle_1407EE450();
    DestroySlots(pObject->aSecond + 5);
    DestroySlots(pObject->aFirst + 5);
}
