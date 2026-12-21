// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x141270D40).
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

// the message whose vtable at slot 0 has 0x0000000141270BB0 (its deleting destructor)
class Object_141270BB0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const SubMessage_141199C50& field2() const {
      return field2_ != NULL ? *field2_ : *default_instance_->field2_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_141270BB0* default_instance_;   // 0x0000000141E10270
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    SubMessage_141199C50* mutable_field2();   // 0x0000000141128AF0

    Object_141270BB0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000141270D40
    int ByteSize() const;

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    SubMessage_141199C50* field2_;
    ::google::protobuf::uint32 field1_;
    ::google::protobuf::uint32 field3_;
    ::google::protobuf::uint32 field4_;
};

// 0x00000001412710D0
int Object_141270BB0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field1());
    }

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
