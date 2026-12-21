// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1411ABAD0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1411AD4B0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411AD4B0>(const Message_1411AD4B0& value);   // 0x00000001411ADC60
}  // namespace internal
}  // namespace protobuf
}  // namespace google
class Message_1411A97D0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411A97D0>(const Message_1411A97D0& value);   // 0x00000001411AE4A0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

// the message whose vtable at slot 0 has 0x00000001411AB8D0 (its deleting destructor)
class Object_1411AB8D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411AD4B0& field2() const {
      return field2_ != NULL ? *field2_ : *default_instance_->field2_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411A97D0& field3() const {
      return field3_ != NULL ? *field3_ : *default_instance_->field3_;
    }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_1411A97D0& field4() const {
      return field4_ != NULL ? *field4_ : *default_instance_->field4_;
    }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field7() const { return field7_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411AB8D0* default_instance_;   // 0x0000000141E0F9E8
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_1411AD4B0* mutable_field2();   // 0x0000000141103540
    Message_1411A97D0* mutable_field3();   // 0x0000000141199F70
    Message_1411A97D0* mutable_field4();   // 0x000000014119A030

    Object_1411AB8D0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411ABAD0
    int ByteSize() const;

private:
    inline void set_has_field7() { _has_bits_[0] |= 0x00000008u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411AD4B0* field2_;
    Message_1411A97D0* field3_;
    Message_1411A97D0* field4_;
    ::google::protobuf::uint64 field7_;
};

// 0x00000001411ABF80
int Object_1411AB8D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411AD4B0 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2());
    }

    // optional .Message_1411A97D0 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field3());
    }

    // optional .Message_1411A97D0 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field4());
    }

    // optional uint64 field7 = 7;
    if (has_field7()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field7());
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
