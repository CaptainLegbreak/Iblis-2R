// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x141194870).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1411965D0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411965D0>(const Message_1411965D0& value);   // 0x00000001411968F0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
bool sub_00000001411965D0(::google::protobuf::io::CodedInputStream* input, Message_1411965D0* value);   // 0x00000001411965D0

enum Object_141194620_Field2 {
  Object_141194620_Field2_0 = 0,
  Object_141194620_Field2_1 = 1
};

inline bool Object_141194620_Field2_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x0000000141194620 (its deleting destructor)
class Object_141194620 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411965D0& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline Object_141194620_Field2 field2() const { return field2_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_141194620* default_instance_;   // 0x0000000141E0F948
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_1411965D0* mutable_field1();   // 0x00000001410ED3D0
    inline void set_field2(Object_141194620_Field2 value) {
      assert(Object_141194620_Field2_IsValid(value));
      set_has_field2();
      field2_ = value;
    }

    Object_141194620();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000141194870
    int ByteSize() const;

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411965D0* field1_;
    Object_141194620_Field2 field2_;
};

// 0x0000000141194BC0
int Object_141194620::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411965D0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional enum Object_141194620_Field2 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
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
