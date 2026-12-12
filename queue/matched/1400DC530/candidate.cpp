// RapidJSON (MIT): GenericValue::GetDouble
struct JsonValue
{
	enum
	{
		kIntFlag    = 0x0020,
		kUintFlag   = 0x0040,
		kInt64Flag  = 0x0080,
		kDoubleFlag = 0x0200,
	};

	union
	{
		int i;
		unsigned int u;
		__int64 i64;
		unsigned __int64 u64;
		double d;
	} n;                        // +0x00
	char pad08[6];
	unsigned short flags;       // +0x0E

	double GetDouble() const;
};

// 0x00000001400DC530
double JsonValue::GetDouble() const
{
	if ((flags & kDoubleFlag) != 0) return n.d;
	if ((flags & kIntFlag) != 0)    return n.i;
	if ((flags & kUintFlag) != 0)   return n.u;
	if ((flags & kInt64Flag) != 0)  return static_cast<double>(n.i64);
	return static_cast<double>(n.u64);
}
