#include <new>

struct Entry_140D5FEF0
{
    float fKey;                             // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08

    bool operator<(const Entry_140D5FEF0& tOther) const { return fKey < tOther.fKey; }
};

template <typename T>
inline void promote_heap(T* first, long long topPosition, long long position, T value)
{
    for (long long parentPosition = (position - 1) >> 1; (position > topPosition) && (first[parentPosition] < value); parentPosition = (position - 1) >> 1)
    {
        first[position] = first[parentPosition];
        position = parentPosition;
    }
    first[position] = value;
}

template <typename T>
inline void adjust_heap(T* first, long long topPosition, long long heapSize, long long position, const T& value)
{
    long long childPosition = (2 * position) + 2;
    for (; childPosition < heapSize; childPosition = (2 * childPosition) + 2)
    {
        if (first[childPosition] < first[childPosition - 1])
            --childPosition;
        first[position] = first[childPosition];
        position = childPosition;
    }
    if (childPosition == heapSize)
    {
        first[position] = first[childPosition - 1];
        position = childPosition - 1;
    }
    promote_heap(first, topPosition, position, value);
}

template <typename T>
inline void make_heap(T* first, T* last)
{
    const long long heapSize = last - first;
    if (heapSize >= 2)
    {
        for (long long parentPosition = (heapSize >> 1) - 1;; --parentPosition)
        {
            T temp(first[parentPosition]);
            adjust_heap(first, parentPosition, heapSize, parentPosition, temp);
            if (parentPosition == 0)
                break;
        }
    }
}

template <typename T>
inline void sort_heap(T* first, T* last)
{
    while ((last - first) > 1)
    {
        --last;
        alignas(8) char aTemp[sizeof(T)];
        T& tempBottom = *new (aTemp) T(*last);
        *last = *first;
        adjust_heap(first, 0LL, last - first, 0LL, tempBottom);
    }
}

// Sorts the entries by their key with a heap (EASTL's make_heap and sort_heap).
// 0x0000000140D5FEF0
void sub_0000000140D5FEF0(Entry_140D5FEF0* pFirst, Entry_140D5FEF0* pLast)
{
    make_heap(pFirst, pLast);
    sort_heap(pFirst, pLast);
}
