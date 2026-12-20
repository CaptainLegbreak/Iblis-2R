// Ported by tools/clone_port.py from the verified 0x0000000141211B10 (Object_14125FC70::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_000000014125FC70 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1412617C0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1412617C0>(const Message_1412617C0& value);   // 0x0000000141261A60
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class SubMessage_14125E7C0;
class Message_14125E7C0;
SubMessage_14125E7C0* sub_000000014125E7C0(Message_14125E7C0* pThis);   // 0x000000014125E7C0

// the message whose vtable at slot 0 has 0x0000000141211A10 (its deleting destructor)
class Object_14125FC70 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1412617C0& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_14125FC70* default_instance_;   // 0x0000000141E101C0
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14125FC70();

    bool sub_000000014125FC70(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1412617C0* field1_;
};

// 0x000000014125FE70
int Object_14125FC70::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1412617C0 field1 = 1;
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
