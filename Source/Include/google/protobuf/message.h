// google::protobuf::Message as protobuf 2.5/2.6 declares it (BSD-3-Clause, Google Inc.): the base of every full
// (non-lite) generated message. Its virtuals follow MessageLite's twelve as slots 12..18; the addresses are
// Message's own implementations, which every generated message that does not override them shares (279 of the
// image's message vtables agree on each). Only the class is reproduced, not the rest of the library.
#pragma once
#include "google/protobuf/message_lite.h"

namespace google {
namespace protobuf {

class Descriptor;
class Reflection;

struct Metadata
{
    const Descriptor* descriptor;
    const Reflection* reflection;
};

class Message : public MessageLite
{
public:
    inline Message() {}
    // out of line in message.cc (an empty body); LTCG inlined it into every derived destructor
    virtual ~Message() {}

    virtual Message* New() const = 0;
    virtual void CopyFrom(const Message& from);
    virtual void MergeFrom(const Message& from);
    virtual void DiscardUnknownFields();                                                  // 0x0000000140A69960
    virtual int SpaceUsed() const;                                                        // 0x0000000140A69B70

    string GetTypeName() const;                                                           // 0x0000000140A69840
    void Clear();
    bool IsInitialized() const;
    string InitializationErrorString() const;                                             // 0x0000000140A698A0
    void CheckTypeAndMergeFrom(const MessageLite& other);                                 // 0x0000000140A69660
    bool MergePartialFromCodedStream(io::CodedInputStream* input);
    int ByteSize() const;
    void SerializeWithCachedSizes(io::CodedOutputStream* output) const;

private:
    virtual void SetCachedSize(int size) const;

public:
    virtual const Reflection* GetReflection() const;                                      // 0x0000000140711E60
    virtual Metadata GetMetadata() const = 0;
};

}  // namespace protobuf
}  // namespace google
