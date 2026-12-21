// Ported by tools/clone_port.py from the verified 0x0000000140D65A00 (Object_140742EB0::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_0000000140742EB0 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_140748F50 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000140749520
};
class Message_14075B8D0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014073DF70
};
class CodedInput_14122C5C0;
class Message_14073D9F0;
bool sub_0000000140724AF0(CodedInput_14122C5C0* input, Message_14073D9F0* value);   // 0x0000000140724AF0
class Message_14073FB60 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407408A0
};



void* mutable_field2(void* pThis);   // 0x00000001404E56B0

// the message whose vtable at slot 0 has 0x0000000140D65820 (its deleting destructor)
class Object_140742EB0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_140748F50& field1(const Object_140742EB0* default_instance) const {
      return field1_ != NULL ? *static_cast<const Message_140748F50*>(field1_) : *static_cast<const Message_140748F50*>(default_instance->field1_);
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14075B8D0& field2(const Object_140742EB0* default_instance) const {
      return field2_ != NULL ? *static_cast<const Message_14075B8D0*>(field2_) : *static_cast<const Message_14075B8D0*>(default_instance->field2_);
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14073FB60& field3(const Object_140742EB0* default_instance) const {
      return field3_ != NULL ? *static_cast<const Message_14073FB60*>(field3_) : *static_cast<const Message_14073FB60*>(default_instance->field3_);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_140742EB0* default_instance_;   // 0x0000000141DDCE28
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_140748F50* mutable_field1();   // 0x0000000140718AE0
    Message_14073FB60* mutable_field3();   // 0x00000001404E5770

    Object_140742EB0();

    bool sub_0000000140742EB0(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
    void* field2_;
    void* field3_;
};

// 0x00000001407432B0
int Object_140742EB0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_140742EB0* default_instance = default_instance_;
    // optional .Message_140748F50 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1(default_instance));
    }

    // optional .Message_14075B8D0 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2(default_instance));
    }

    // optional .Message_14073FB60 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field3(default_instance));
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
