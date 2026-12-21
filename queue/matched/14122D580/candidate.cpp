// Ported by tools/clone_port.py from the verified 0x0000000141211B10 (Object_14122CAE0::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_000000014122CAE0 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14122E630;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14122E630>(const Message_14122E630& value);   // 0x000000014122E8D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
bool sub_000000014122E630(::google::protobuf::io::CodedInputStream* input, Message_14122E630* value);   // 0x000000014122E630

class SubMessage_14122B450;
class Message_14122B450;
SubMessage_14122B450* sub_000000014122B450(Message_14122B450* pThis);   // 0x000000014122B450

// the message whose vtable at slot 0 has 0x0000000141211A10 (its deleting destructor)
class Object_14122CAE0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14122E630& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14122CAE0* default_instance_;   // 0x0000000141E10010
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14122CAE0();

    bool sub_000000014122CAE0(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14122E630* field1_;
};

// 0x000000014122D580
int Object_14122CAE0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_14122E630 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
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
