// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1411F5510).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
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
class Message_1411AA2A0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411AAA20
};

// the message whose vtable at slot 0 has 0x00000001411F52D0 (its deleting destructor)
class Object_1411F52D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Helper_0000000140C60AA0& field1(const Object_1411F52D0* default_instance) const {
      return field1_ != NULL ? *field1_ : *default_instance->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Helper_0000000140C60AA0& field2(const Object_1411F52D0* default_instance) const {
      return field2_ != NULL ? *field2_ : *default_instance->field2_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_1411AD4B0& field3(const Object_1411F52D0* default_instance) const {
      return field3_ != NULL ? *field3_ : *default_instance->field3_;
    }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_1411AA2A0& field4(const Object_1411F52D0* default_instance) const {
      return field4_ != NULL ? *field4_ : *default_instance->field4_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411F52D0* default_instance_;   // 0x0000000141E0FC90
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Helper_0000000140C60AA0* mutable_field1();   // 0x0000000140C60AA0
    Helper_0000000140C60AA0* mutable_field2();   // 0x0000000140C35770
    Message_1411AD4B0* mutable_field3();   // 0x00000001411DC540
    Message_1411AA2A0* mutable_field4();   // 0x00000001411DC880

    Object_1411F52D0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411F5510
    int ByteSize() const;

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Helper_0000000140C60AA0* field1_;
    Helper_0000000140C60AA0* field2_;
    Message_1411AD4B0* field3_;
    Message_1411AA2A0* field4_;
};

// 0x00000001411F5A20
int Object_1411F52D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_1411F52D0* default_instance = default_instance_;
    // optional .Helper_0000000140C60AA0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1(default_instance));
    }

    // optional .Helper_0000000140C60AA0 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2(default_instance));
    }

    // optional .Message_1411AD4B0 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field3(default_instance));
    }

    // optional .Message_1411AA2A0 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field4(default_instance));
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
