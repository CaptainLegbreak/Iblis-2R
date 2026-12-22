// The elements sort by their key alone.
struct Payload_1408C92C0
{
    int aWords[4];
};
struct Item_1408C92C0
{
    int nKey;                               // 0x00
    Payload_1408C92C0 tPayload;             // 0x04

    Item_1408C92C0(const Item_1408C92C0&) = default;
    Item_1408C92C0& operator=(const Item_1408C92C0& t) { nKey = t.nKey; tPayload = t.tPayload; return *this; }
};
struct Greater_1408C92C0
{
    bool operator()(const Item_1408C92C0& a, const Item_1408C92C0& b) const { return a.nKey < b.nKey; }
};

template <class T, class Compare>
inline void promote_heap(T* first, long long topPosition, long long position, const T& value, Compare compare)
{
    for (long long parentPosition = (position - 1) >> 1; (position > topPosition) && compare(*(first + parentPosition), value); parentPosition = (position - 1) >> 1)
    {
        *(first + position) = *(first + parentPosition);
        position = parentPosition;
    }
    *(first + position) = value;
}

template <class T, class Compare>
inline void adjust_heap(T* first, long long topPosition, long long heapSize, long long position, const T& value, Compare compare)
{
    long long childPosition = (2 * position) + 2;
    for (; childPosition < heapSize; childPosition = (2 * childPosition) + 2)
    {
        if (compare(*(first + childPosition), *(first + (childPosition - 1))))
            --childPosition;
        *(first + position) = *(first + childPosition);
        position = childPosition;
    }
    if (childPosition == heapSize)
    {
        *(first + position) = *(first + (childPosition - 1));
        position = childPosition - 1;
    }
    promote_heap<T, Compare>(first, topPosition, position, value, compare);
}

void sub_00000001408C92C0(Item_1408C92C0* first, Item_1408C92C0* last);   // 0x00000001408C92C0

// Heap-sorts the range by key: builds the heap, then moves the top to the end one element at a time.
// 0x00000001408C5450
void sub_00000001408C5450(Item_1408C92C0* first, Item_1408C92C0* last)
{
    Greater_1408C92C0 compare;
    sub_00000001408C92C0(first, last);
    while ((last - first) > 1)
    {
        --last;
        const Item_1408C92C0 tempBottom(*last);
        *last = *first;
        adjust_heap<Item_1408C92C0, Greater_1408C92C0>(first, (long long)0, (long long)(last - first), 0, tempBottom, compare);
    }
}
