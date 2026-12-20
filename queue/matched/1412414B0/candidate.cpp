// A protobuf 2.x generated message (only scalar fields): the compiler makes its vtable and deleting
// destructor from the class, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"

class Object_1412414B0 : public ::google::protobuf::Message
{
public:
    Object_1412414B0();
    virtual ~Object_1412414B0() {}

    Object_1412414B0* New() const;   // 0x0000000141241520
    void Clear();   // 0x000000014071A780
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014071A7F0
    int ByteSize() const;   // 0x000000014071A990
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x000000014071A8D0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x000000014071A940
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x0000000141241590
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x0000000141241830

private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1412414B0::Object_1412414B0() {}

// 0x00000001412414B0 thunk vdtor:Object_1412414B0
