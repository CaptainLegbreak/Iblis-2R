// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1411E21F0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Helper_0000000140C60AA0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Helper_0000000140C60AA0>(const Helper_0000000140C60AA0& value);   // 0x000000014118E1C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
class Message_1411AD4B0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411AD4B0>(const Message_1411AD4B0& value);   // 0x00000001411ADC60
}  // namespace internal
}  // namespace protobuf
}  // namespace google

// the message whose vtable at slot 0 has 0x00000001411E2040 (its deleting destructor)
class Object_1411E2040 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Helper_0000000140C60AA0& field1(const Object_1411E2040* default_instance) const {
      return field1_ != NULL ? *field1_ : *default_instance->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411AD4B0& field2(const Object_1411E2040* default_instance) const {
      return field2_ != NULL ? *field2_ : *default_instance->field2_;
    }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411E2040* default_instance_;   // 0x0000000141E0FD70
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Helper_0000000140C60AA0* mutable_field1();   // 0x0000000140C60AA0
    Message_1411AD4B0* mutable_field2();   // 0x00000001411036F0

    Object_1411E2040();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411E21F0
    int ByteSize() const;

private:
    inline void set_has_field5() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000020u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Helper_0000000140C60AA0* field1_;
    Message_1411AD4B0* field2_;
    bool field5_;
    bool field6_;
    bool field7_;
    bool field8_;
};

// 0x00000001411E2800
int Object_1411E2040::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_1411E2040* default_instance = default_instance_;
    // optional .Helper_0000000140C60AA0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1(default_instance));
    }

    // optional .Message_1411AD4B0 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2(default_instance));
    }

    // optional bool field5 = 5;
    if (has_field5()) {
      total_size += 1 + 1;
    }

    // optional bool field6 = 6;
    if (has_field6()) {
      total_size += 1 + 1;
    }

    // optional bool field7 = 7;
    if (has_field7()) {
      total_size += 1 + 1;
    }

    // optional bool field8 = 8;
    if (has_field8()) {
      total_size += 1 + 1;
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
