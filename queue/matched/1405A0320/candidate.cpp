struct sub_00000001405A0320_Entry
{
    char aData[0x38];
};

struct sub_00000001405A0320_Object
{
    char aUnk00[0x38];
    sub_00000001405A0320_Entry* pEntries;   // 0x38
};

template <class T>
inline void sub_00000001405A0320_Swap(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

// Swaps two entries of the object's array.
// 0x00000001405A0320
void sub_00000001405A0320(sub_00000001405A0320_Object* pObject, long long nFirst, long long nSecond)
{
    sub_00000001405A0320_Swap(pObject->pEntries[nFirst], pObject->pEntries[nSecond]);
}
