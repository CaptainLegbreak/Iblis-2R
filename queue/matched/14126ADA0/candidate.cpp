// A protobuf 2.x generated message (only scalar fields): the compiler makes its vtable and deleting
// destructor from the class, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"

class Object_14126ADA0 : public ::google::protobuf::Message
{
public:
    Object_14126ADA0();
    virtual ~Object_14126ADA0() {}

    Object_14126ADA0* New() const;   // 0x000000014126AE10
    void Clear();   // 0x0000000140A98A80
    bool IsInitialized() const;   // 0x0000000140AA5660
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014126AE80
    int ByteSize() const;   // 0x000000014126B090
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x000000014126AF90
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x000000014126B020
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x000000014126B160
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x000000014126B410

private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14126ADA0::Object_14126ADA0() {}

// 0x000000014126ADA0 thunk vdtor:Object_14126ADA0
