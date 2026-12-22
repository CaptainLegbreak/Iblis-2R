// A protobuf 2.x generated message (only scalar fields): the compiler makes its vtable and deleting
// destructor from the class, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"

class Object_14127D140 : public ::google::protobuf::Message
{
public:
    Object_14127D140();
    virtual ~Object_14127D140() {}

    Object_14127D140* New() const;   // 0x000000014127D1B0
    void Clear();   // 0x00000001411A84E0
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411A8550
    int ByteSize() const;   // 0x000000014127D220
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x00000001411A86D0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x00000001411A8780
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x000000014127D270
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x000000014127D3B0

private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14127D140::Object_14127D140() {}

// 0x000000014127D140 thunk vdtor:Object_14127D140
