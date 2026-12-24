typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_140067040
{
	int nId;
	Handle_140067040(Handle_140067040&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_140067040();
};

struct Result_140067040
{
	void* p;
	~Result_140067040();
};

struct Inner_140067040
{
	Result_140067040 Add(Handle_140067040 tHandle);   // 0x00000001400607B0
};

struct Outer_140067040
{
	char pad00[8];
	Inner_140067040 tInner;   // +0x08
	Result_140067040 Add(Handle_140067040&& tHandle);
};

// 0x0000000140067040
Result_140067040 Outer_140067040::Add(Handle_140067040&& tHandle)
{
	return tInner.Add(Move(tHandle));
}
