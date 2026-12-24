// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

template <class T>
struct Span_1402957E0
{
    const T* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
};

template <class T>
struct ArrayBase_1402957E0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;      // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityWord;
    };

    __forceinline ArrayBase_1402957E0(T* pStorage, unsigned long long nRoom)
        : nSize(0)
    {
        pData = pStorage;
        nCapacityWord = 0x8000000000000010ull;
    }

    static __forceinline void Copy(const T* pFirst, const T* pLast, T* pDest)
    {
        for (; pFirst != pLast; ++pFirst, ++pDest)
            ::new (pDest) T(*pFirst);
    }

    __forceinline void Append(const T* pFirst, const T* pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            T* pDest = pData;
            if (nCount > 16)
            {
                pDest = static_cast<T*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(T), 0x10));
                pData = pDest;
                nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFFull;
            }
            Copy(pFirst, pLast, pDest);
            nSize = nCount;
        }
    }
};

// An array with room for sixteen elements in itself; larger ones go to the heap.
template <class T>
struct InlineArray_1402957E0 : ArrayBase_1402957E0<T>
{
    unsigned char aStorage[16 * sizeof(T)];   // 0x18

    template <class S>
    __forceinline explicit InlineArray_1402957E0(const S& tOther)
        : ArrayBase_1402957E0<T>(reinterpret_cast<T*>(&aStorage), 16)
    {
        this->Append(tOther.pData, tOther.pData + tOther.nSize);
    }
    __forceinline InlineArray_1402957E0(const InlineArray_1402957E0& tOther)
        : ArrayBase_1402957E0<T>(reinterpret_cast<T*>(&aStorage), 16)
    {
        this->Append(tOther.pData, tOther.pData + tOther.nSize);
    }
};

struct Element_1402957E0
{
    int nId;                                // 0x00
    InlineArray_1402957E0<unsigned long long> tValues;   // 0x08
};

typedef InlineArray_1402957E0<Element_1402957E0> Array_1402957E0;

// Builds an array of up to sixteen elements in place (more on the heap) from a range of elements, copying each one.
// 0x00000001402957E0
Array_1402957E0* sub_00000001402957E0(Array_1402957E0* pThis, const Span_1402957E0<Element_1402957E0>* pSource)
{
    return ::new (static_cast<void*>(pThis)) Array_1402957E0(*pSource);
}
