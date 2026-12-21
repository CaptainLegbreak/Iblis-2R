// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x140D71BE0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_140759840;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_140759840>(const Message_140759840& value);   // 0x000000014075AC60
}  // namespace internal
}  // namespace protobuf
}  // namespace google
bool sub_000000014075AA30(::google::protobuf::io::CodedInputStream* input, Message_140759840* value);   // 0x000000014075AA30

// the message whose vtable at slot 0 has 0x0000000140D719F0 (its deleting destructor)
class Object_140D719F0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_140759840& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_140D719F0* default_instance_;   // 0x0000000141DEB8C8
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_140759840* mutable_field1();   // 0x0000000140D70FB0

    Object_140D719F0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000140D71BE0
    int ByteSize() const;

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_140759840* field1_;
};

// 0x0000000140D71DE0
int Object_140D719F0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_140759840 field1 = 1;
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
