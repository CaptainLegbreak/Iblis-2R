// google::protobuf::MessageLite as protobuf 2.5/2.6 declares it (BSD-3-Clause, Google Inc.): the base of every
// generated message in the image. Its vtable at 0x000000014176C5F0 has exactly these twelve slots in this order,
// the pure ones as _purecall; no 3.x release has that layout (they add New(Arena*), arena and parse slots).
// Only the class is reproduced here, not the rest of the library: declarations with the image's addresses.
#pragma once
#include "google/protobuf/stubs/common.h"   // uint8, and string as Blizzard built it

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

namespace google {
namespace protobuf {


namespace io {
class CodedInputStream;
class CodedOutputStream;
}

class MessageLite
{
public:
    inline MessageLite() {}
    // out of line in message_lite.cc (an empty body); LTCG inlined it into every derived destructor
    virtual ~MessageLite() {}

    virtual string GetTypeName() const = 0;
    virtual MessageLite* New() const = 0;
    virtual void Clear() = 0;
    virtual bool IsInitialized() const = 0;
    virtual string InitializationErrorString() const;                                     // 0x0000000140A7D8C0
    virtual void CheckTypeAndMergeFrom(const MessageLite& other) = 0;
    virtual bool MergePartialFromCodedStream(io::CodedInputStream* input) = 0;
    virtual int ByteSize() const = 0;
    virtual void SerializeWithCachedSizes(io::CodedOutputStream* output) const = 0;
    virtual uint8* SerializeWithCachedSizesToArray(uint8* target) const;                  // 0x0000000140A7DFF0
    virtual int GetCachedSize() const = 0;
};

}  // namespace protobuf
}  // namespace google
