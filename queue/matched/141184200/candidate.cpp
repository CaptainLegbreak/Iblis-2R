// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x141184000).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141184D70;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141184D70>(const Message_141184D70& value);   // 0x00000001411906D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
bool sub_00000001411904D0(::google::protobuf::io::CodedInputStream* input, Message_141184D70* value);   // 0x00000001411904D0

// the message whose vtable at slot 0 has 0x0000000141183E80 (its deleting destructor)
class Object_141183E80 : public ::google::protobuf::Message
{
public:
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141184D70& field8() const {
      return field8_ != NULL ? *field8_ : *default_instance_->field8_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_141183E80* default_instance_;   // 0x0000000141E0F8B0
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_141184D70* mutable_field8();   // 0x0000000141170AA0

    Object_141183E80();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000141184000
    int ByteSize() const;

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141184D70* field8_;
};

// 0x0000000141184200
int Object_141183E80::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_141184D70 field8 = 8;
    if (has_field8()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field8());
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
