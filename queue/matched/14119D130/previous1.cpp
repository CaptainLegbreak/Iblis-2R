// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14119CE20).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class SubMessage_141199C50;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<SubMessage_141199C50>(const SubMessage_141199C50& value);   // 0x00000001411AC8A0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
bool sub_00000001411AC5C0(::google::protobuf::io::CodedInputStream* input, SubMessage_141199C50* value);   // 0x00000001411AC5C0
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

// the message whose vtable at slot 0 has 0x000000014119CC90 (its deleting destructor)
class Object_14119CC90 : public ::google::protobuf::Message
{
public:
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const SubMessage_141199C50& field2() const {
      return field2_ != NULL ? *field2_ : *default_instance_->field2_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14119CC90* default_instance_;   // 0x0000000141E0F9B8
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    SubMessage_141199C50* mutable_field2();   // 0x0000000141199C50

    Object_14119CC90();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014119CE20
    int ByteSize() const;

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    SubMessage_141199C50* field2_;
    ::google::protobuf::uint32 field3_;
    ::google::protobuf::uint32 field4_;
};

// 0x000000014119D130
int Object_14119CC90::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .SubMessage_141199C50 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2());
    }

    // optional fixed32 field3 = 3;
    if (has_field3()) {
      total_size += 1 + 4;
    }

    // optional uint32 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field4());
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
