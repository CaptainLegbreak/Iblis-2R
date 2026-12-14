inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

struct Slot_14092A390
{
    char data[0x10];
    Slot_14092A390() { sub_00000001403264A0(this); }
};

struct Object_14092A390
{
    Slot_14092A390 aSlots[4];               // 0x00
    float fScale;                           // 0x40
    void* aPointers[10];                    // 0x48

    Object_14092A390() : fScale(1.0f)
    {
        for (int i = 0; i < 10; ++i)
            aPointers[i] = nullptr;
    }
};

// Constructs the object: the four slots, a scale of 1.0 and ten cleared pointers.
// 0x000000014092A390
Object_14092A390* sub_000000014092A390(Object_14092A390* pThis)
{
    pThis->Object_14092A390::Object_14092A390();
    return pThis;
}
