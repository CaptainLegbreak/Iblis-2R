// The part of Blizzard's vector protobuf's inline code uses: the elements, their number, the capacity.
#pragma once

template <class T>
struct BlzVector
{
    T* pData;                       // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10

    unsigned long long size() const { return nSize; }
    bool empty() const { return nSize == 0; }
    void clear() { nSize = 0; }
    T& operator[](unsigned long long nIndex) { return pData[nIndex]; }
    const T& operator[](unsigned long long nIndex) const { return pData[nIndex]; }
};
