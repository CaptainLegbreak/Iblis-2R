// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14072BF80).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class sub_000000014073F6D0_Object : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407408A0
};
class Message_14072B450 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407504D0
};
class Message_14072B500 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407569E0
};
class Sub_14072B5C0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Sub_14072B5C0>(const Sub_14072B5C0& value);   // 0x00000001407185E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

// the message whose vtable at slot 0 has 0x000000014072BD30 (its deleting destructor)
class Object_14072BD30 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const sub_000000014073F6D0_Object& field1(const Object_14072BD30* default_instance) const {
      return field1_ != NULL ? *field1_ : *default_instance->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14072B450& field2(const Object_14072BD30* default_instance) const {
      return field2_ != NULL ? *field2_ : *default_instance->field2_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14072B500& field3(const Object_14072BD30* default_instance) const {
      return field3_ != NULL ? *field3_ : *default_instance->field3_;
    }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Sub_14072B5C0& field4(const Object_14072BD30* default_instance) const {
      return field4_ != NULL ? *field4_ : *default_instance->field4_;
    }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field5() const { return field5_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14072BD30* default_instance_;   // 0x0000000141DDCDA0
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    sub_000000014073F6D0_Object* mutable_field1();   // 0x000000014072B3E0
    Message_14072B450* mutable_field2();   // 0x000000014072B450
    Message_14072B500* mutable_field3();   // 0x000000014072B500
    Sub_14072B5C0* mutable_field4();   // 0x000000014072B5C0

    Object_14072BD30();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014072BF80
    int ByteSize() const;

private:
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    sub_000000014073F6D0_Object* field1_;
    Message_14072B450* field2_;
    Message_14072B500* field3_;
    Sub_14072B5C0* field4_;
    ::google::protobuf::uint64 field5_;
};

// 0x000000014072C520
int Object_14072BD30::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_14072BD30* default_instance = default_instance_;
    // optional .sub_000000014073F6D0_Object field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1(default_instance));
    }

    // optional .Message_14072B450 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2(default_instance));
    }

    // optional .Message_14072B500 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field3(default_instance));
    }

    // optional .Sub_14072B5C0 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field4(default_instance));
    }

    // optional uint64 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field5());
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
