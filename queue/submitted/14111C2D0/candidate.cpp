struct sub_000000014111C2D0_Callable { virtual void Unk00(); virtual void Invoke(const int* pValue); };
struct sub_000000014111C2D0_Function { void* pStorage;
    sub_000000014111C2D0_Callable* getObject() { if (*reinterpret_cast<const unsigned char*>(this) & 1) return reinterpret_cast<sub_000000014111C2D0_Callable*>(reinterpret_cast<unsigned long long>(pStorage) & ~1ull); return reinterpret_cast<sub_000000014111C2D0_Callable*>(this); } };
struct sub_000000014111C2D0_Owner { char pad0x00[0x10]; sub_000000014111C2D0_Function tFunction; /*0x10*/ };

// 0x000000014111C2D0
void sub_000000014111C2D0(sub_000000014111C2D0_Owner* pThis)
{
    if (pThis->tFunction.getObject() != nullptr)
    {
        int nValue = 0x138E;
        pThis->tFunction.getObject()->Invoke(&nValue);
    }
}
