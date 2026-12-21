// Ported by tools/clone_port.py from the verified 0x0000000140D73DC0 (Object_14126B5D0::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_000000014126B5D0 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_140748F50;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_140748F50>(const Message_140748F50& value);   // 0x00000001411AC8A0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
class CodedInput_14122C5C0;
class SubMessage_141199C50;
bool sub_00000001411AC5C0(CodedInput_14122C5C0* input, SubMessage_141199C50* value);   // 0x00000001411AC5C0

class SubMessage_141199C50;
class Message_141199C50;
SubMessage_141199C50* sub_0000000141199C50(Message_141199C50* pThis);   // 0x0000000141199C50

// the message whose vtable at slot 0 has 0x0000000140D73C30 (its deleting destructor)
class Object_14126B5D0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_140748F50& field1() const {
      return field1_ != NULL ? *static_cast<const Message_140748F50*>(field1_) : *static_cast<const Message_140748F50*>(default_instance_->field1_);
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field2() const { return field2_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14126B5D0* default_instance_;   // 0x0000000141E10268
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14126B5D0();

    bool sub_000000014126B5D0(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
    ::google::protobuf::uint64 field2_;
};

// 0x000000014126B870
int Object_14126B5D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_140748F50 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional uint64 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field2());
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
